🕹️ 2. Pong (OLED + 2 Buttons)

  🔌 Wiring

OLED (SSD1306 I²C):

VCC → 5V

GND → GND

SCL → A5

SDA → A4

Buttons:

Button 1 → D2 (other side → GND)

Button 2 → D3 (other side → GND)

⚙️ How it works

OLED draws a paddle at the bottom and a ball bouncing around.

Press button left/right → paddle moves.

If ball hits paddle → it bounces back and score +1.

If ball misses paddle → Game Over.