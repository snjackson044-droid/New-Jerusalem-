#!/usr/bin/env bash
# Local check mirroring .github/workflows/newjerusalem.yml.
# Usage: bash scripts/newjerusalem-check.sh
# Runs in a temp directory so the runtime files
# (newjerusalem_*.txt) do not pollute the repo.
set -euo pipefail

cd "$(dirname "$0")/.."

workdir="$(mktemp -d)"
trap 'rm -rf "$workdir"' EXIT
g++ -std=c++17 -Wall -Wextra -o "$workdir/newjerusalem" newjerusalem.cpp
cd "$workdir"

echo "Test 1: start up and shut down"
output=$(printf '0\n' | ./newjerusalem)
echo "$output" | grep -q "NEW JERUSALEM AI"
echo "$output" | grep -q "Pursue truth, preserve knowledge"
echo "$output" | grep -q "New Jerusalem AI shutting down."

echo "Test 2: system status"
output=$(printf '11\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Knowledge records: 0"
echo "$output" | grep -q "Inquiry engine: Active"
echo "$output" | grep -q "Chronology engine: Active"

echo "Test 3: add knowledge and search for it"
output=$(printf '1\nHistory\nTest Record\nTest knowledge entry\n\n3\ntest\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Knowledge record saved. ID: 1"
echo "$output" | grep -q "Test Record"

echo "Test 4: character remembers a name across runs"
output=$(printf '10\nmy name is Saul\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "I will remember that your name is Saul"
output=$(printf '10\nwhat is my name?\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Your name is Saul"

echo "Test 5: character teaches and recalls a fact"
output=$(printf '10\nremember that my favourite colour is blue\nwhat is my favourite colour?\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Remembered: your favourite colour is blue"
echo "$output" | grep -q "Your favourite colour is blue"

echo "Test 6: character answers about the ecosystem"
output=$(printf '10\ntell me about FoxMail\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "FoxMail"
echo "$output" | grep -q "Outlook"

echo "Test 7: character searches knowledge from chat"
output=$(printf '10\nsearch test\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Test Record"

echo "Test 8: character adds knowledge from chat"
output=$(printf '10\nadd knowledge\nScience\nChat Record\nAdded from the character\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "Knowledge record saved"

echo "Test 9: character is honest about live news"
output=$(printf '10\nwhat are the top news stories today?\nbye\n\n0\n' | ./newjerusalem)
echo "$output" | grep -q "no live news feed"

echo "All NEW JERUSALEM checks passed."
