第一次作业

任务一:对应Assignment1\_Task1,使用delay(250),更新了之前的错误周期.

任务二:对应Assignment1\_Task2,使用ElapsedCallback.

任务三:对应Assignment1\_Task3.

\---



第二次作业

任务一:对应Assignment2\_Task1

任务二:对应Assignment2\_Task2

任务三:对应Assignment2\_Task3



任务二 PWM 参数：

TIM3 PSC=71，ARR=999  → 1kHz，占空比 = CCR/1000 LED

TIM4 PSC=71，ARR=9999 → 100Hz，占空比 = CCR/10000 舵机

舵机CCR=500+角度/180\*2000

任务三 ADC：

电压=adc\_raw\*3300/4095



第三次作业



任务一(串口版):对应Assignment3\_Task1

任务一(USB版):对应Assignment3\_Task1\_USB

任务二:对应Assignment3\_Task2



任务一说明:

命令固定3字节,A5为帧头,第二字节为角度,第三字节为CRC8

CRC8使用讲义提供的CRCs.c,初值0xFF,调用CRC08\_Verify校验整帧

舵机PWM:TIM4,PSC=71,ARR=9999,周期10ms(100Hz)

角度换算:CCR = 500 + 角度/180\*2000

即CCR 500对应0度(5%占空比),CCR 2500对应180度(25%占空比)



任务二说明:

串口收到两行字符串后,双重循环找最长公共连续子串

用if(k>best)保证并列时取第一行中先出现的那个

无公共片段时回复NONE

