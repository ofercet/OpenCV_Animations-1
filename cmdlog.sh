#!/bin/bash
# Usage: ./cmdlog.sh <your command>
# Logs command and output to .history.log

LOGFILE="$PWD/.history.log"

# Log the command
{
  echo "\n===== $(date) ====="
  echo "> $@"
} >> "$LOGFILE"

# Run the command, log output and errors
"$@" 2>&1 | tee -a "$LOGFILE"

# Log exit code
EXIT_CODE=${PIPESTATUS[0]}
echo "[exit code: $EXIT_CODE]" >> "$LOGFILE"
exit $EXIT_CODE
