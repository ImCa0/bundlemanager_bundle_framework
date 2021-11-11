# Copyright (c) 2021 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#      http://www.apache.org/licenses/LICENSE-2.0
# 
#  Unless required by applicable law or agreed to in writing, software
#  distributed under the License is distributed on an "AS IS" BASIS,
#  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#  See the License for the specific language governing permissions and
#  limitations under the License.
 
sleepSeconds=20

rm -rf /data/formmgr
mkdir /data/formmgr

chown system /data/formmgr
chgrp system /data/formmgr

for  i in $(seq 1 256)
do
    echo {\"${i}\":{\"abilityName\":\"FormStServiceAbilityA\",\"bundleName\":\"com.form.formsystemtestservicea\",\"formId\":${i},\"formName\":\"Form_Js001\",\"formUserUids\":[2116],\"moduleName\":\"formmodule001\"}} > "/data/formmgr/${i}.json";
    chown system /data/formmgr/${i}.json
    chgrp system /data/formmgr/${i}.json
done

for  i in $(seq 257 512)
do
    echo {\"${i}\":{\"abilityName\":\"FormStServiceAbilityA\",\"bundleName\":\"com.form.formsystemtestservicea\",\"formId\":${i},\"formName\":\"Form_Js001\",\"formUserUids\":[2117],\"moduleName\":\"formmodule001\"}} > "/data/formmgr/${i}.json";
    chown system /data/formmgr/${i}.json
    chgrp system /data/formmgr/${i}.json
done

sleep 2
echo "kill foundation"
pgrep foundation | xargs kill -9

echo "sleep ${sleepSeconds} seconds"
sleep ${sleepSeconds}

formStorage=`fm query -s`
echo "get form storage:"
echo "${formStorage}"

sleep 2
echo "kill foundation"
pgrep foundation | xargs kill -9

echo "sleep ${sleepSeconds} seconds"
sleep ${sleepSeconds}

newFormStorage=`fm query -s`
echo "get form storage after FMS restart:"
echo "${newFormStorage}"

if [ "${formStorage}" == "${newFormStorage}" ]; then
    echo "form storage verify OK"
else
    echo "form storage verify NG"
fi

rm -rf /data/formmgr

exit
