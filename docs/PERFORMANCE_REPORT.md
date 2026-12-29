# Speed report (29 December 2026, 12:03)
Measured on a computer without a graphics chip, in a test browser. These numbers show only how long the game's own thinking takes for each picture, not the drawing on a real iPhone. A phone has 16.7 ms for each picture at 60 pictures a second.

| Ride | normal picture | slow pictures (1 of 100) | longest, at the start | draw calls | triangles |
|---|---|---|---|---|---|
| Explore | 0.3 ms | 9.9 ms | 202 ms | 117 to 152 | 450 000 to 530 000 |
| Calm ride | 0.2 ms | 2.6 ms | 170 ms | 168 to 186 | 476 000 to 501 000 |
| Beat the train | 0.2 ms | 3.5 ms | 161 ms | 156 to 166 | 479 000 to 500 000 |
| Train jump | 0.2 ms | 2.2 ms | 189 ms | 162 to 171 | 421 000 to 465 000 |
| Outlaw race | 0.3 ms | 3.2 ms | 147 ms | 183 to 196 | 785 000 to 804 000 |
| The Widow gang | 0.2 ms | 2.6 ms | 145 ms | 194 to 217 | 770 000 to 811 000 |

- The new ground, materials, grass and reflections make each point of the picture more work for the graphics chip. That part could not be measured here.
- The longest picture is once, when a ride begins.
- Not measured: a real iPhone, iPad or Mac. Real pictures a second, battery and heat are not known. "Show speed of the game" in Settings, Picture shows the real number on your phone.
- The game lowers the picture quality by itself when a phone is slow.
