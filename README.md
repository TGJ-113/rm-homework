# 第五次作业

运用FREERTOS共建立四个任务，按照学长上课分别独立文件，input_task对应输入检测和ADC采集、control_task对应舵机控制、message_task对应串口收发数据核验、LED_task对应LED控制

## input_task

改变了以前的消抖跟keysking学习的一种消抖方式，采集方式复用之前代码，然后进行了模式的配置
## control_task

为了避免角度跳变抽搐，采用了固定最大增加度数来尽量平滑控制，根据不同模式匹配对应控制，但共用一套速度限制
## message_task

本打算用阻塞收发，但是AI说会丢数据，所以跟着keysking学习的中断队列，并且学习了他的状态机接受核验
## led_task

沿用之前代码思路，配置三个模式，改变了原来依据定时器闪烁的代码