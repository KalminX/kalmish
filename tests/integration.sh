#!/bin/bash
set -e

pass=0
fail=0

run_test() {
    desc=$1
    cmd=$2
    expected=$3

    output=$(echo "$cmd" | ./kalmish)

    if [[ "$output" == *"$expected"* ]]; then
        echo "✅ $desc"
        ((pass++))
    else
        echo "❌ $desc"
        ((fail++))
    fi
}

echo "Running integration tests..."

run_test "List files" "ls" "src"
run_test "Change directory to src" "cd src && pwd" "/src"
run_test "Invalid command" "foobar123" "command not found"

echo
echo "Tests completed: $((pass+fail))"
echo "  Passed: $pass"
echo "  Failed: $fail"

if [[ $fail -gt 0 ]]; then
    exit 1
fi
