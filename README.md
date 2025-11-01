# Ball on Inclined Plane Simulator

A physics simulator for a ball rolling down an inclined plane using SDL2 and Box2D.

## Features

- Adjustable friction coefficient
- Adjustable ball weight (density)
- Adjustable incline angle
- Real-time physics simulation with Box2D
- Visual rendering with SDL2

## Dependencies

- SDL2
- Box2D (version 3.x)
- GCC or compatible C compiler
- Math library

## Installation

### Ubuntu/Debian
```bash
sudo apt-get install libsdl2-dev libbox2d-dev
```

### Build
```bash
make
```

## Usage

Run the simulator:
```bash
./ball_simulator
```

## Controls

- **F/V**: Decrease/Increase friction (range: 0.0 - 1.0)
- **W/E**: Decrease/Increase ball weight (range: 0.1 - 5.0)
- **A/D**: Decrease/Increase angle (range: 0° - 90°)
- **SPACE**: Start the simulation
- **R**: Reset the simulation with current parameters
- **ESC**: Quit

## How it Works

The simulator creates a Box2D physics world with gravity. The inclined plane is a static body rotated at the specified angle, and the ball is a dynamic circular body that responds to gravity and friction. When you press SPACE, the physics simulation begins and the ball rolls down the incline according to the laws of physics.

Adjust the parameters before starting or reset to try different configurations!
