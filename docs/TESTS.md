# Original browser test report (29 December 2026)

These results came with the source export. They cover automated rides and screenshots in a test browser before the final keyboard fix. See the [version 1.0 checks](RELEASE.md) for tests of the packaged files. The original run did not include a native Xcode build, physical device tests or a listening test.
## Every ride, from the start to the last page (robot rider)
| Ride | Result |
|---|---|
| Story, all 60 chapters | finished |
| Practice, Adventure, Journey, Lost horses, Cave, Ride of the day | finished |
| Horse race, Apple Rush, Show jumping, Slalom, Smooth ride, Dressage, Endurance | finished |
| Night patrol, The bell, Wild pictures, Barrel racing, The treasure, The herd, The mail | finished |
| Ride with a friend, Train jump (44 wagons), Beat the train | finished |
| Bosses: White Fang, Avalanche, Phantom, Storm, Breaking lake, Black stallion, Mountain King, The gang, The Widow gang, The last ride | finished. Mountain King was lost once and won once |
| Championship | only the first race was finished by the robot |
| Calm ride, Endless | ridden 1500 m, they have no end |
| Explore | ridden for some minutes in every land and into the ocean, no finish |
## Other tests
- The riding circle with one finger and with a second finger on Gallop, on phone and iPad sizes, also when the page loses focus or gets a "cancel". Not tested on a real phone.
- All 38 rides start without an error.
- 60 pauses and 25 restarts in a row in 8 rides: fine. The number of objects does not grow.
- Time running out in Apple Rush, and 0 hearts in 4 rides: the last page comes and the menu works.
- Progress, sound on or off, and the music setting stay after the page is loaded again.
- More than 40 falls of five kinds: he got up and rode on every time.
- The camera was never inside a thing in 32 rides, on a phone size and a computer size.
- Jumps in time never cost a heart and count once.
- Wolves: none vanished in view in three adventures. Fox: still inside a thing in about 1 of 100 pictures, deer less.
- The map, the rider page, the horse page and Care were looked at on phone, iPad and computer sizes.
