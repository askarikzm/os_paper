#!/bin/bash
# conditional command excution and state Resoultion
echo "enter a number:"
read num
if [ "$num" -gt 0 ]
then
    echo "the number is postive value : $num"
elif [ "$num" -lt 0 ]
then
    echo "the number is negative"
else 
    echo "the. number is zero"
fi    