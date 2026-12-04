#!/usr/bin/env python3
"""Dump the sources of every kernel the current build compiles."""
import pathlib, runpy, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split
thread_split.DUMP_DIR = pathlib.Path(sys.argv[1])
thread_split.install()
sys.argv = [str(HERE / "inmodel_program_cost.py"), *sys.argv[2:]]
runpy.run_path(str(HERE / "inmodel_program_cost.py"), run_name="__main__")
