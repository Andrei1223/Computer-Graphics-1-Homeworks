#!/bin/bash



# check if argument is provided
if [ $# -eq 0 ]; then
    echo "Usage: $0 <lab|tema><number>"
    echo "Example: $0 lab3"
    echo "Example: $0 tema2"
    exit 1
fi


input=$1
type=""
number=""


if [[ $input =~ ^(lab|tema)([0-9]+)$ ]]; then
    type="${BASH_REMATCH[1]}"
    number="${BASH_REMATCH[2]}"
else
    echo "Error: Use 'lab<number>' or 'tema<number>'"
    exit 1
fi

MAIN_FILE="src/main.cpp"


namespace="m1"

# create the new class instantiation line
if [ "$type" == "lab" ]; then
    new_line="    World *world = new ${namespace}::Lab${number}();"
else
    new_line="    World *world = new ${namespace}::Tema${number}();"
fi


cp "$MAIN_FILE" "${MAIN_FILE}.backup"


sed -i.tmp "/World \*world = new/c\\
$new_line" "$MAIN_FILE"


rm -f "${MAIN_FILE}.tmp"

# compile the code
mkdir build
cd build
cmake .. && make && ./bin/Debug/GFXFramework 
