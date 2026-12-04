// Inject a diagnostic `PYTHONPATH` and force `ONPU_REPLAY_PROFILE` into the reference worker.
//
// The reference app builds its worker environment itself (`onpu/runtime.py:environment`):
// it sets PYTHONPATH to `backend:oNPU`, which drops our probe directory, and it then applies the
// checkpoint-selected recipe, which explicitly sets `ONPU_REPLAY_PROFILE=0`. Both happen before
// `execve` and before the model is built, so there is no Python-level hook we can reach: a
// `sitecustomize` in the probe directory is never imported, and setting the variable in our own
// environment is overwritten by the recipe.
//
// This shim is loaded into the app with LD_PRELOAD (the same mechanism the ioctl probe already
// uses) and does exactly two things, only when the markers below are set:
//
//   REF_INJECT_PYTHONPATH=<dir>  prepend <dir> to the worker's PYTHONPATH at exec, so the probe's
//                                `sitecustomize` runs inside the worker that builds NativeReplay
//   REF_FORCE_PROFILE=1          ignore the recipe's later `ONPU_REPLAY_PROFILE=0` so the replay
//                                emits per-call timestamps and its emitted C
//
// Both are diagnostic-only. Timestamps add per-call overhead, so a run with REF_FORCE_PROFILE=1 is
// for names, order and kernel bodies, never for a rate.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static const char *inject_path(void) { return getenv("REF_INJECT_PYTHONPATH"); }
static int force_profile(void) {
  const char *v = getenv("REF_FORCE_PROFILE");
  return v != NULL && v[0] != '\0' && v[0] != '0';
}

// Rewrites the envp handed to execve. The allocation leaks on purpose: it must outlive the call,
// and the process is about to be replaced.
static char **rewrite(char *const envp[]) {
  const char *inject = inject_path();
  int force = force_profile();
  if (inject == NULL && !force) return (char **)envp;
  size_t n = 0;
  while (envp != NULL && envp[n] != NULL) n++;
  char **out = (char **)calloc(n + 3, sizeof(char *));
  size_t k = 0;
  int saw_path = 0, saw_profile = 0;
  for (size_t i = 0; i < n; i++) {
    const char *e = envp[i];
    if (inject != NULL && strncmp(e, "PYTHONPATH=", 11) == 0) {
      const char *rest = e + 11;
      size_t len = strlen(inject) + 1 + strlen(rest) + 12;
      char *s = (char *)malloc(len);
      if (rest[0] == '\0') snprintf(s, len, "PYTHONPATH=%s", inject);
      else snprintf(s, len, "PYTHONPATH=%s:%s", inject, rest);
      out[k++] = s;
      saw_path = 1;
    } else if (force && strncmp(e, "ONPU_REPLAY_PROFILE=", 20) == 0) {
      out[k++] = strdup("ONPU_REPLAY_PROFILE=1");
      saw_profile = 1;
    } else {
      out[k++] = (char *)e;
    }
  }
  if (inject != NULL && !saw_path) {
    size_t len = strlen(inject) + 12;
    char *s = (char *)malloc(len);
    snprintf(s, len, "PYTHONPATH=%s", inject);
    out[k++] = s;
  }
  if (force && !saw_profile) out[k++] = strdup("ONPU_REPLAY_PROFILE=1");
  out[k] = NULL;
  return out;
}

typedef int (*execve_fn)(const char *, char *const[], char *const[]);
typedef int (*execv_fn)(const char *, char *const[]);
extern char **environ;

__attribute__((visibility("default"))) int execve(const char *path, char *const argv[], char *const envp[]) {
  static execve_fn real;
  if (real == NULL) real = (execve_fn)dlsym(RTLD_NEXT, "execve");
  return real(path, argv, rewrite(envp));
}

__attribute__((visibility("default"))) int execv(const char *path, char *const argv[]) {
  static execv_fn real;
  if (real == NULL) real = (execv_fn)dlsym(RTLD_NEXT, "execv");
  return real(path, argv);
}

// `os.environ.update(recipe_environment)` in the worker calls putenv; keep our diagnostic override.
__attribute__((visibility("default"))) int putenv(char *string) {
  typedef int (*fn)(char *);
  static fn real;
  if (real == NULL) real = (fn)dlsym(RTLD_NEXT, "putenv");
  if (force_profile() && strncmp(string, "ONPU_REPLAY_PROFILE=", 20) == 0) return 0;
  return real(string);
}

__attribute__((visibility("default"))) int setenv(const char *name, const char *value, int overwrite) {
  typedef int (*fn)(const char *, const char *, int);
  static fn real;
  if (real == NULL) real = (fn)dlsym(RTLD_NEXT, "setenv");
  if (force_profile() && strcmp(name, "ONPU_REPLAY_PROFILE") == 0) return 0;
  return real(name, value, overwrite);
}
