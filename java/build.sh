#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p out
javac -d out $(find src -name "*.java")
echo "Run: java -cp out fsa.Demo"