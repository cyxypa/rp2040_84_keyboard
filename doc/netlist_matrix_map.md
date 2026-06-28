# Netlist-derived matrix and LED map

## GPIO map

| Net | RP2040 GPIO | Firmware role |
|---|---:|---|
| COL0 | GPIO3 | Matrix column output, active high |
| COL1 | GPIO4 | Matrix column output, active high |
| COL2 | GPIO5 | Matrix column output, active high |
| COL3 | GPIO6 | Matrix column output, active high |
| COL4 | GPIO7 | Matrix column output, active high |
| COL5 | GPIO8 | Matrix column output, active high |
| COL6 | GPIO10 | Matrix column output, active high |
| COL7 | GPIO11 | Matrix column output, active high |
| COL8 | GPIO12 | Matrix column output, active high |
| COL9 | GPIO13 | Matrix column output, active high |
| COL10 | GPIO14 | Matrix column output, active high |
| COL11 | GPIO21 | Matrix column output, active high |
| COL12 | GPIO22 | Matrix column output, active high |
| COL13 | GPIO23 | Matrix column output, active high |
| COL14 | GPIO24 | Matrix column output, active high |
| COL15 | GPIO25 | Matrix column output, active high |
| COL16 | GPIO2 | Matrix column output, reserved/EC11 switch path |
| ROW0 | GPIO26 | Matrix row input, pulldown |
| ROW1 | GPIO20 | Matrix row input, pulldown |
| ROW2 | GPIO17 | Matrix row input, pulldown |
| ROW3 | GPIO16 | Matrix row input, pulldown |
| ROW4 | GPIO15 | Matrix row input, pulldown |
| ROW5 | GPIO9 | Matrix row input, pulldown |
| RGB_DATA | GPIO27 | RGB LED data to 74AHCT1G125 buffer |
| SDA | GPIO18 | OLED I2C1 SDA |
| SCL | GPIO19 | OLED I2C1 SCL |


## OLED map

`OLED1` is a 0.91 inch SSD1306 I2C module in the netlist. Its connections are:

| OLED pin | Net | RP2040 connection | Firmware role |
|---:|---|---|---|
| 1 | GND | GND | OLED ground |
| 2 | +3V3 | +3V3 | OLED supply |
| 3 | SCL | GPIO19 | I2C1 SCL |
| 4 | SDA | GPIO18 | I2C1 SDA |

R7 and R8 are 5.1kΩ pull-up resistors to +3V3 for SCL and SDA respectively. The rot90 firmware keeps this hardware mapping unchanged and rotates the OLED framebuffer clockwise in software.

## Matrix key positions

| Row | Col0 | Col1 | Col2 | Col3 | Col4 | Col5 | Col6 | Col7 | Col8 | Col9 | Col10 | Col11 | Col12 | Col13 | Col14 | Col15 | Col16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ROW0 | key_esc | key_f1 | key_f2 | key_f3 | key_f4 | key_f5 | key_f6 | key_f7 | key_f8 | key_f9 | key_f10 | key_f11 | key_f12 | key_func1 | key_func2 | key_func3 | — |
| ROW1 | key_~ | key_1 | key_2 | key_3 | key_4 | key_5 | key_6 | key_7 | key_8 | key_9 | key_0 | key_- | key_= | key_backspace | — | key_func4 | — |
| ROW2 | key_tab | key_q | key_w | key_e | key_r | key_t | key_y | key_u | key_i | key_o | key_p | key_[ | key_] | key_\\ | — | key_func5 | — |
| ROW3 | key_capslock | key_a | key_s | key_d | key_f | key_g | key_h | key_j | key_k | key_l | key_; | key_' | — | key_enter | — | key_func6 | — |
| ROW4 | key_lshfit | key_z | key_x | key_c | key_v | key_b | key_n | key_m | key_, | key_. | key_/ | — | key_rshfit | key_↑ | — | key_func7 | EC11 push |
| ROW5 | key_lctrl | key_win | key_lalt | — | — | key_space | — | — | — | key_ralt | key_fn | key_rctrl | key_← | key_↓ | — | key_→ | — |

## LED chain order

The RGB chain input is `GPIO27 -> buffer -> R9 -> key_func3 DIN`. DOUT then flows in this order:

```text
1 key_func3
2 key_func2
3 key_func1
4 key_f12
5 key_f11
6 key_f10
7 key_f9
8 key_f8
9 key_f7
10 key_f6
11 key_f5
12 key_f4
13 key_f3
14 key_f2
15 key_f1
16 key_esc
17 key_~
18 key_1
19 key_2
20 key_3
21 key_4
22 key_5
23 key_6
24 key_7
25 key_8
26 key_9
27 key_0
28 key_-
29 key_=
30 key_backspace
31 key_func4
32 key_func5
33 key_\\
34 key_]
35 key_[
36 key_p
37 key_o
38 key_i
39 key_u
40 key_y
41 key_t
42 key_r
43 key_e
44 key_w
45 key_q
46 key_tab
47 key_capslock
48 key_a
49 key_s
50 key_d
51 key_f
52 key_g
53 key_h
54 key_j
55 key_k
56 key_l
57 key_;
58 key_'
59 key_enter
60 key_func6
61 key_func7
62 key_↑
63 key_rshfit
64 key_/
65 key_.
66 key_,
67 key_m
68 key_n
69 key_b
70 key_v
71 key_c
72 key_x
73 key_z
74 key_lshfit
75 key_lctrl
76 key_win
77 key_lalt
78 key_space
79 key_ralt
80 key_fn
81 key_rctrl
82 key_←
83 key_↓
84 key_→
```
