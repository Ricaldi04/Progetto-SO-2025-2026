#!/bin/bash

if [ -z "$1" ]; then
  echo "Errore: devi inserire un messaggio di commit!"
  echo "Uso: ./push.sh \"messaggio\""
  exit 1
fi

git add .
git commit -m "$1"
git push
