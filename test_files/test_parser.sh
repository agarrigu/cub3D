#!/bin/bash
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    test.sh                                            :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: algarrig <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/08/26 14:47:51 by algarrig          #+#    #+#              #
#    Updated: 2024/08/26 14:47:51 by algarrig         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

bin="./db_cub3d"

if [[ ! -f $bin ]]; then
	echo
	echo 'no cub3d binary found, runing make'
	
	make debug
fi

run_test()
{
	echo "-----------------------------------------"
	echo "test_file: $1"
	if valgrind --error-exitcode=1 --quiet --leak-check=full $bin $1; then
		echo "valgrind OK"
	else
		echo "valgrind ERROR"
	fi
}

echo
echo "running tests"
echo

for file in test_files/*.cub; do
	run_test $file
done
