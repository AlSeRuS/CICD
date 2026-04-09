#!/bin/bash

path=$(pwd)
echo "Проверяем, что в конечной папке файлов нет:"
ssh vm2@10.20.0.2 ls /usr/local/bin

echo "Копируем s21_cat:"
scp $path/src/cat/s21_cat vm2@10.20.0.2:/usr/local/bin

echo "Копируем s21_grep:"
scp $path/src/grep/s21_grep vm2@10.20.0.2:/usr/local/bin

echo "Копируем script.sh:"
scp $path/src/script.sh vm2@10.20.0.2:/home/vm2

echo "Запускаем script.sh:"
ssh vm2@10.20.0.2 bash /home/vm2/script.sh

count=$(ssh vm2@10.20.0.2 cat s21_count.txt)

# ssh vm2@10.20.0.2 rm /usr/local/bin/s21*
echo "Удаляем временные файлы:"
ssh vm2@10.20.0.2 rm /home/vm2/*.*

if [[ $count != 2 ]]; then
    echo "SCRIPT FAIL"
    exit 1
else
    echo "SCRIPT SUCCESS"
    exit 0
fi