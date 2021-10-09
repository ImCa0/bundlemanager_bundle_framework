abilityName=$1
bundleName=$2
sleepSeconds=20
MaxlinesInOneLoop=22000
linesInOnLoop=5000
loop=1
if [ -n "$3" ]; then
    loopKey=$3
    loop=$((10#${loopKey}))
fi
echo "loop times: ${loop}"
for i in $(seq 1 ${loop})
do
    echo "==========loop: ${i} start=========="
    echo "kill foundation"
    pgrep foundation | xargs kill -9

    echo "sleep ${sleepSeconds} seconds"
    sleep ${sleepSeconds}

    echo "check whether the FMS restart"
    /system/bin/aa start -d aa -a ${abilityName} -b ${bundleName};hilog -a ${MaxlinesInOneLoop} | tail -n ${linesInOnLoop}>>log_loop${loop}.txt

    if [ $? -eq 0 ]; then
        echo "loop ${i}: FMS restart succeed"
        echo "clean host"
        killall -9 ${bundleName}
    else
        echo "loop ${i}: FMS restart failed"
        exit
    fi
done

exit
