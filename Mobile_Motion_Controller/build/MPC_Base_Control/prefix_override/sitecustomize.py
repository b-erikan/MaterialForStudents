import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/install/MPC_Base_Control'
