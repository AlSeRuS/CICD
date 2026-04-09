#!/bin/bash

echo "Проверяем, что файлы на второй машине появились"
ls /usr/local/bin

ls /usr/local/bin >> s21_err.txt
cat s21_err.txt | wc -l >> s21_count.txt

rm s21_err.txt