#!/bin/bash

auteur=$USER
date=$(date +"%d %m %Y")

cat <<EOF > hello_world.cpp
// Script réalisé par $auteur le $date
#include <iostream>
int main()
{
    std::cout << "Hello world" << std::endl;
    return 0;
}
EOF
