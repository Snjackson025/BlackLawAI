#!/bin/bash
# Local check for BlackLawAI9: compile and run a scripted session.
# Usage: run from the repo root (where BlackLawAI.cpp lives).
set -e
cd "$(dirname "$0")/.."
mkdir -p /tmp/blacklaw-check
echo "== Compile =="
g++ -std=c++17 -Wall -Wextra -o /tmp/blacklaw-check/blacklaw9-local BlackLawAI.cpp
echo "== Run =="
printf '1\n3\nTest Case\nTC-001\nMichigan\n4\nContract\nBreach of contract claim\nMichigan\n5\nSigned Agreement\nWritten contract dated Jan 2025\n2025-01-15\nClient files\n6\n2025-01-15\nContract signed\n7\n8\n9\nWhat are my rights?\ndone\n0\n' | /tmp/blacklaw-check/blacklaw9-local > /tmp/blacklaw-check/blacklaw9-output.txt
cat /tmp/blacklaw-check/blacklaw9-output.txt
grep -q "BLACKLAWAI9 LEGAL INTELLIGENCE ENGINE" /tmp/blacklaw-check/blacklaw9-output.txt || { echo "FAIL: missing banner"; exit 1; }
grep -q "Version: 9.1" /tmp/blacklaw-check/blacklaw9-output.txt || { echo "FAIL: wrong version"; exit 1; }
grep -q "Case created successfully." /tmp/blacklaw-check/blacklaw9-output.txt || { echo "FAIL: case not created"; exit 1; }
grep -q "ANALYSIS STATUS: ORGANIZED" /tmp/blacklaw-check/blacklaw9-output.txt || { echo "FAIL: analysis missing"; exit 1; }
grep -q "BlackLawAI9 shutting down." /tmp/blacklaw-check/blacklaw9-output.txt || { echo "FAIL: no clean shutdown"; exit 1; }
echo "ALL CHECKS PASSED"

echo "== Assistant session =="
# Ask loop: ecosystem, case summary, opinion, memory, no-guess fallback,
# honest no-network answer. Runs in a temp dir so blacklaw_memory.txt
# stays out of the repo.
ASSIST_DIR=$(mktemp -d /tmp/blacklaw-assistant.XXXXXX)
cd "$ASSIST_DIR"
printf '3\nTest Case\nTC-001\nMichigan\n9\nTell me about the three-leg hub\nTell me about my case\nWhich project is the best?\nremember my jurisdiction is Michigan\nWhat do you remember?\nWhat is the airspeed velocity of an unladen swallow?\nWhat is the weather today?\ndone\n0\n' | /tmp/blacklaw-check/blacklaw9-local > /tmp/blacklaw-check/blacklaw9-assistant.txt
cat /tmp/blacklaw-check/blacklaw9-assistant.txt
grep -q "71 of 71" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant ecosystem answer"; exit 1; }
grep -q "Latest case — Test Case" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant case summary"; exit 1; }
grep -q "FoxMail is the showcase" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant opinion"; exit 1; }
grep -q "Remembered: my jurisdiction is Michigan" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant remember"; exit 1; }
grep -q "my jurisdiction is Michigan" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant recall"; exit 1; }
grep -q "I do not know that yet. I will not guess." /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: no-guess fallback"; exit 1; }
grep -q "no network in this console build" /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: honest weather answer"; exit 1; }
grep -q "BlackLawAI9 shutting down." /tmp/blacklaw-check/blacklaw9-assistant.txt || { echo "FAIL: assistant session did not shut down cleanly"; exit 1; }
echo "ALL ASSISTANT CHECKS PASSED"
