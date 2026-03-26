# HashMap in C

Simple hashmap implemented in C

Users are expected to free() hashmap.entries after use

Implementation is meant for use only with string keys and integer values

In the case of a collision, value will be inserted at the next free bucket

Hashmap automatically resizes if a new element cannot be inserted, this process is memory and time intensive in comparison to everything else

Many limitations, program was created for use in a MIPS assembler project

Uses a hash function by Bob Jenkins
