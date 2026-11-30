#!/bin/bash

clang-format -i ../src/cat/*.c
clang-format -i ../src/cat/*.h
clang-format -i ../src/common/*.c
clang-format -i ../src/common/*.h

make rebuild -C ../src/cat/

FILETEST="./data/test2.txt"

FILETEST2="./data/test1.txt"

FILETEST3="./data/test3.txt"

MYCATPATH="../src/cat/s21_cat"

RESULTDIR="./results/cat/"



echo "Начало тестирования"

run_test(){

NAME="$1"
FLAG="$2"

cat $FLAG $FILETEST2 $FILETEST $FILETEST3> "${RESULTDIR}original_cat(${FLAG}).txt"

$MYCATPATH $FLAG $FILETEST2 $FILETEST $FILETEST3 > "${RESULTDIR}s21_cat(${FLAG}).txt"

if diff -q "${RESULTDIR}original_cat(${FLAG}).txt" "${RESULTDIR}s21_cat(${FLAG}).txt" > /dev/null 
then
    echo "$NAME Файлы одинаковые"
else
    echo "$NAME Файлы разные"    
fi
}

run_test "Показывать конец строки (-e)" "-e"

run_test "Нумерация непустых (-b)" "-b"

run_test "Нумерация всех строк (-n)" "-n"

run_test "Удаление пустых строк (-s)" "-s"

run_test "Показывать табы (-t)" "-t"

run_test "Взаимоисключающие (-n) и (-b)" "-n -b"

run_test "Взаимоисключающие (-n) и (-s)" "-n -s"

run_test "Длинное (--squeeze-blank)" "--squeeze-blank"

run_test "Много флагов" "-e -s -b -t"




