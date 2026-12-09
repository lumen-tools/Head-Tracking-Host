## What's new in 3.0.2

- **The volume is right from the start.** With *Volume keys control output* on, the app sometimes started too quietly and only got the right volume once a volume key was pressed. The cause: the headphones are set to the system volume, and if the first attempt right after start failed (device not ready yet), it was only repeated at the next volume key – until then the volume was turned down twice. Now the headphones are kept at the system volume all the time, so it is right within a moment of starting. At start the headphones take the system volume; switching the option on by hand still starts from the headphones' volume, so nothing gets louder. The soft two-second fade-in at start stays.

## Also in this version (from 3.0.1)

- **A device that is connected later comes back with its own buffer size and sample rate.** Before, while the save state's device was not connected (VSH Direct), the setup switched to 256 samples and 48 kHz and stayed there after connecting it. Now buffer size, sample rate and channels stay exactly as in the save state, and the save state no longer shows unsaved changes because of it.
