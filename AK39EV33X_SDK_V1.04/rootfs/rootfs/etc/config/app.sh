#!/bin/sh

sha1sum_check(){
	$1 > /dev/null
	if [[ "$?" -eq "0" ]];then
		echo -e "[$1] File verification passed."
	else
		echo -e "[$1] File corruption, restore backup."
		tar -xzvf /etc/config/two_wire_camera.update -C /etc/config/
	fi
}

if test  -f "/etc/config/two_wire_camera/net_camera" ;then
	cd /etc/config/two_wire_camera/
	sha1sum_check "sha1sum -c net_camera.sha1"
else
	if test  -f "/etc/config/two_wire_camera.update" ;then
		echo -e "File does not exist, restore backup."
		tar -xzvf /etc/config/two_wire_camera.update -C /etc/config/
	fi
fi


if [ -f "/etc/config/two_wire_camera/net_camera" ]
then
	echo "Start running the user program."
	/etc/config/two_wire_camera/net_camera &
fi
