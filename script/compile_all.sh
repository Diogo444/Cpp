#!/bin/bash

# Création du dossier compile s'il n'existe pas
mkdir -p ../compile

# Pour chaque fichier .cpp dans le dossier courant
for cpp_file in *.cpp; do
    # Vérifier que le fichier existe (pour éviter le cas où *.cpp ne trouve rien)
    if [ -f "$cpp_file" ]; then
        # Extraire le nom du fichier sans l'extension .cpp
        filename=$(basename "$cpp_file" .cpp)
        
        echo "Compilation de $cpp_file..."
        
        # Compiler le fichier et placer l'exécutable dans le dossier compile
        g++ "$cpp_file" -o "../compile/$filename"
        
        # Vérifier si la compilation a réussi
        if [ $? -eq 0 ]; then
            echo "✓ Compilation réussie pour $filename"
        else
            echo "✗ Erreur de compilation pour $filename"
        fi
    fi
done

echo "Compilation terminée ! Les exécutables se trouvent dans le dossier 'compile'"