#!/usr/bin/env bash
set -euo pipefail
set -x

GODOT_BIN="$1"
QA_PROJECT="$2"
OUTPUT_IMAGE="$3"
OUTPUT_LOG="${OUTPUT_IMAGE}.log"
OUTPUT_XWD="${OUTPUT_IMAGE}.xwd"

openbox --sm-disable >/dev/null 2>&1 &
WINDOW_MANAGER_PID=$!
"$GODOT_BIN" --editor --path "$QA_PROJECT" > "$OUTPUT_LOG" 2>&1 &
EDITOR_PID=$!
trap 'kill "$EDITOR_PID" 2>/dev/null || true; wait "$EDITOR_PID" 2>/dev/null || true; kill "$WINDOW_MANAGER_PID" 2>/dev/null || true; wait "$WINDOW_MANAGER_PID" 2>/dev/null || true; rm -f "$OUTPUT_XWD"' EXIT
WINDOW_ID=""
for attempt in $(seq 1 30); do
  WINDOW_ID="$(xdotool search --onlyvisible --name Godot | head -n 1 || true)"
  if [[ -n "$WINDOW_ID" ]]; then break; fi
  sleep 1
done
if [[ -z "$WINDOW_ID" ]]; then
  cat "$OUTPUT_LOG"
  exit 1
fi
wmctrl -ir "$WINDOW_ID" -b add,maximized_vert,maximized_horz
sleep 10
if ! kill -0 "$EDITOR_PID" 2>/dev/null; then
  cat "$OUTPUT_LOG"
  exit 1
fi
if ! grep -Fq '[LSG] shell theme applied' "$OUTPUT_LOG"; then
  cat "$OUTPUT_LOG"
  exit 1
fi
xwd -root -silent -out "$OUTPUT_XWD"
convert "$OUTPUT_XWD" "$OUTPUT_IMAGE"
