#!/bin/bash

clang-format -i ../src/grep/*.c
clang-format -i ../src/grep/*.h
clang-format -i ../src/common/*.c
clang-format -i ../src/common/*.h

make rebuild -C ../src/grep/

FILETEST1="data/test1.txt"
FILETEST2="data/test2.txt"
FILETEST3="data/test3.txt"

MYGREPPATH="../src/grep/s21_grep"

RESULTDIR="./results/grep/"



echo "Начало тестирования"

run_test(){

NAME="$1"
ARGS="$2"

grep $ARGS > "${RESULTDIR}original_grep(${NAME}).txt"

$MYGREPPATH $ARGS > "${RESULTDIR}s21_grep(${NAME}).txt"

if diff -q "${RESULTDIR}original_grep(${NAME}).txt" "${RESULTDIR}s21_grep(${NAME}).txt" > /dev/null 
then
    echo "$NAME Файлы одинаковые"
else
    echo "$NAME Файлы разные"    
fi
}

run_test "С шаблоном №1 (-e)" "-e finished ${FILETEST1} ${FILETEST2} ${FILETEST3}"

run_test "С шаблонами №2 (-e) (-e)" "-e finished ${FILETEST1} ${FILETEST2} ${FILETEST3} -e world"

run_test "С шаблонами №3 (-e) (-i)" "-e finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -e world -i"

run_test "С шаблонами №4 (-e) (-i) (-v)" "-e finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -e world -i -v"

run_test "С шаблонами №5 (-e) (-i) (-c)" "-e finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -e world -i -c"

run_test "С шаблонами №6 (-e) (-i) (-c) (-l)" "-e finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -e world -i -c -l"

run_test "С шаблонами №7 (-e) (-i) (-n)" "-n -e finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -e world -i"

run_test "Простой шаблон (-i) (-n)" "-n finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -i"

# Оригинальный grep не может обработать такой запрос и вешает терминал. Мой grep выводит ошибку: "Не удалось открыть файл: wor"
#run_test "Некорректный ввод (-i) (-n)" "-n finished ${FILETEST1} ${FILETEST3} ${FILETEST2} -i - wor"
