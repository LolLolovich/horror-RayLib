PLAYER

can move, can look + effect of walking, can run + stamina

Data:

position, rotation, speed, runSpeed, staminaMax, staminaVal

CAMERA

can look, can shake (3 different: idle, walk, run +bored when stamina over)

Data:

position, rotation, sencivity, FOV, shakeIlde, shakeWalk, shakeRun, rotationYLimit



**MAIN.cpp**

PLAYER

│

├── Movement

│   ├── Can move

│   ├── Walking

│   └── Running

│

├── Stamina

│   ├── Max stamina

│   ├── Current stamina

│   ├── Drain while running

│   └── Regeneration

│

└── CAMERA

&#x20;   ├── Look

&#x20;   ├── Sensitivity

&#x20;   ├── FOV

&#x20;   ├── Vertical rotation limit

&#x20;   │

&#x20;   └── Camera Shake

&#x20;       ├── Idle

&#x20;       ├── Walk

&#x20;       ├── Run

&#x20;       └── Exhausted





GAME

│

├── Initialize

│   ├── Create window

│   ├── Disable cursor

│   ├── Set FPS

│   └── Initialize Player

│

├── Game Loop

│   │

│   ├── INPUT

│   │

│   ├── UPDATE

│   │   └── Player

│   │       ├── Camera rotation

│   │       ├── Movement

│   │       ├── Running

│   │       ├── Stamina

│   │       └── Camera shake

│   │

│   └── DRAW

│       ├── BeginDrawing()

│       │

│       ├── ClearBackground()

│       │

│       ├── BeginMode3D()

│       │   └── Draw World

│       │

│       ├── EndMode3D()

│       │

│       ├── Draw UI

│       │

│       └── EndDrawing()

│

└── Shutdown

&#x20;   └── CloseWindow()

