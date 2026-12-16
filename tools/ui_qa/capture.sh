#!/usr/bin/env bash
set -euo pipefail
set -x

GODOT_BIN="$1"
QA_PROJECT="$2"
OUTPUT_IMAGE="$3"
OUTPUT_LOG="${OUTPUT_IMAGE}.log"
OUTPUT_XWD="${OUTPUT_IMAGE}.xwd"

"$GODOT_BIN" --editor --path "$QA_PROJECT" --quit-after 90 > "$OUTPUT_LOG" 2>&1 &
EDITOR_PID=$!
trap 'kill "$EDITOR_PID" 2>/dev/null || true; wait "$EDITOR_PID" 2>/dev/null || true; rm -f "$OUTPUT_XWD"' EXIT
sleep 25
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
