# 1. CAN 장치 끄기 (혹시 켜져 있을 경우를 대비해 리셋)
sudo ip link set can0 down

# 2. 비트레이트 1M(1000000)로 설정하고 켜기
sudo ip link set can0 up type can bitrate 1000000

# 3. 상태 확인
ip link show can0
설치 후

터미널 창 3개 열고

ros2 launch robstride_hardware_interface robstride.launch.py

ros2 lifecycle set hardware_interface_node configure
ros2 lifecycle set hardware_interface_node activate

ros2 run pub_test test_node 


