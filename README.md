# Line Follower Bot
<p>
  A Line Follower Robot is an autonomous robot that follows a predefined path using three IR sensors. The sensors continuously detect the position of the line and send data to an Arduino microcontroller. 
  Based on the sensor readings, a PID (Proportional-Integral-Derivative) control algorithm calculates the error between the robot's current position and the center of the line. 
  The controller then adjusts the speeds of the left and right motors through a motor driver, enabling smooth and accurate movement. 
  PID control minimizes oscillations, improves stability, and enhances tracking performance, making the robot suitable for automation, transportation, and robotics applications.
</p>

## Initial PID values

<code> Kp = 25;  Ki = 0;  Kd = 15;</code>
<br>
  <b> Base Speed </b> = 120;

## Tuning guide
<b>Bot oscillates rapidly</b> ➜ decrease Kp <br>
<b>Bot reacts slowly</b> ➜ increase Kp <br>
<b>Bot overshoots turns</b> ➜ increase Kd <br>
<b>Bot drifts after long runs</b> ➜ add small Ki (0.01–0.1)

## Better error model

For smoother tracking, use weighted sensor positions:

Left   = -1,
Center =  0,
Right  = +1

## Compute:

error = (L*(-1) + C*(0) + R*(1)) / activeSensors;
