#!/bin/bash
read -p "Enter expression (e.g., 5 + 3): " a op b
case $op in
    '+') echo $(($a + $b)) ;;
    '-') echo $(($a - $b)) ;;
    '*') echo $(($a * $b)) ;;
    '/') echo $(($a / $b)) ;;
esac


digital clock
#!/bin/bash
while true; do
    clear
    date
    sleep 1
done


network chec
#!/bin/bash
ping -c1 google.com &>/dev/null && echo "Connected" || echo "Not connected"



sort 10
#!/bin/bash
echo "Enter 10 numbers:"
read -a nums
printf "%s\n" "${nums[@]}" | sort -n | tr '\n' ' '
echo


colored hello
#!/bin/bash
echo -e "\033[1;5;31mHello World\033[0m"  # Bold, blink, red


file check
#!/bin/bash
if [ -f "$2/$1" ]; then
    echo "Exists"
else
    echo "Not found"
fi


disk usage
#!/bin/bash
df -h


locate
#!/bin/bash
find / -name "$1" 2>/dev/null


download webpage
#!/bin/bash
wget -O page.html "$1"


#!/bin/bash
history | awk '{print $2}' | sort | uniq -c | sort -nr | head -5


#!/bin/bash
if [ -x "$1" ]; then
    echo "Executable"
    chmod -x "$1"
fi



#!/bin/bash
tr -cs 'A-Za-z' '\n' < wonderland.txt | tr 'A-Z' 'a-z' | sort | uniq -c | sort -nr



concat file
#!/bin/bash
if [ $# -lt 2 ]; then
    echo "Error" >&2
    exit 1
fi
for file in "$@"; do
    if [ ! -f "$file" ]; then
        echo "File not found" >&2
        exit 1
    fi
done
cat "$@"


download
#!/bin/bash
lftp -c "open $1; get $2"


