#! /bin/bash
function read_dir(){
    for file in `ls $1`
    do
        if [ -d $1"/"$file ]

        then
            read_dir $1"/"$file
        else
            echo $1"/"$file
            chmod 644 $1"/"$file
        fi
    done
}

read_dir internal_overlay_install_test14
read_dir internal_overlay_install_test15
read_dir internal_overlay_install_test18
read_dir target_module_entry_fa_model
read_dir target_module_entry_lower_version_fa
read_dir target_module_feature1

