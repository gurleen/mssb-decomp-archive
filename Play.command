#!/bin/sh
# Double-click in Finder to run the launcher in Terminal.
exec python3 "$(dirname "$0")/play.py" "$@"
