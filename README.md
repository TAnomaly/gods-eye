# God's Eye Watching Me - Enhanced SDL3 Game

A breathtakingingly beautiful mystical game where the God's Eye watches your every movement in an ethereal realm. Experience the sensation of being watched from above as you navigate through a stunning, mystical world filled with advanced visual effects.

## Features

- **Dynamic God's Eye**: A magnificently rendered watching eye that follows your movements with glow and lighting effects
- **Stunning Mystical World**: Explore a vast, otherworldly realm with gradient backgrounds, floating orbs, and mystical pillars
- **Advanced Atmospheric Effects**: Enhanced particle systems, dynamic lighting, and mystical weather effects
- **Game Objectives**: Complete quests scattered throughout the beautifully rendered world
- **Visual Feedback**: The eye reacts to your presence with blinking, tracking, and aura effects
- **Smooth Camera**: Dynamic camera system with zoom, rotation, and subtle screen shake
- **Particle Trails**: Leave beautiful glowing trails as you move through the world
- **Dynamic Weather**: Mystical ambiance with ethereal weather effects
- **Lighting System**: Simulated lighting with pulsing glow effects

## Game Controls

- **W / Up Arrow**: Move Up
- **S / Down Arrow**: Move Down  
- **A / Left Arrow**: Move Left
- **D / Right Arrow**: Move Right
- **ESC**: Quit the game

## Objective

Navigate through the stunning mystical realm and complete all objectives while feeling the constant, beautiful gaze of the God's eye watching over you with enhanced visual effects.

## Installation and Running

### Prerequisites

- SDL3 development libraries
- GCC compiler

### Installation

```bash
# Navigate to the project directory
cd /home/tugmirk/Desktop/boring

# Install SDL3 dependencies (Ubuntu/Debian)
sudo apt-get install libsdl3-dev

# Alternative for other package managers:
# Fedora: sudo dnf install SDL3-devel
# Arch: sudo pacman -S sdl3
```

### Building and Running

```bash
# Navigate to the project directory
cd /home/tugmirk/Desktop/boring

# Build all game versions
make

# Run the stunning enhanced version (recommended)
make run
# Or directly:
./gods_eye_game_stunning

# Run the basic version
make run-basic
# Or directly:
./gods_eye_game_sdl3
```

## Game Versions

- **Basic Version** (`gods_eye_game_sdl3`): Original version with core features
- **Stunning Enhanced Version** (`gods_eye_game_stunning`): Advanced visual effects, lighting, weather, and particle systems (recommended)

## Game Mechanics

- **Player**: You control the eye character that moves around the beautifully rendered world
- **God's Eye**: A mystical eye with glow and aura effects that watches your movement from above
- **Objectives**: Reach the glowing, pulsing marked locations to complete the game
- **Particles**: Mystical particles follow you with beautiful trails and glow effects
- **Camera**: The view dynamically follows your character with subtle zoom, rotation, and screen shake
- **Weather**: Ethereal weather effects enhance the mystical atmosphere
- **Lighting**: Dynamic simulated lighting with pulsing effects throughout the world

## Visual Elements

- **Background**: Beautiful gradient mystical purple/blue world with floating orbs and pillars
- **Player**: The eye texture (tUy-LC___400x400.jpg) with rotation and movement effects
- **God's Eye**: A stunning watching eye with aura, glow, and blink effects that follows you
- **UI**: Elegant semi-transparent health bar, score display, and objective indicators
- **Effects**: Advanced particle systems, pulsing zoom, weather effects, lighting, and screen shake
- **Weather**: Mystical floating particles that drift through the world
- **Lighting**: Pulsing light sources throughout the mystical realm with glow effects

## Code Structure

- `gods_eye_game_sdl3.c`: Original game source code
- `gods_eye_game_stunning.c`: Enhanced game with advanced visual effects
- `Makefile`: Build configuration for both versions
- `tUy-LC___400x400.jpg`: Eye texture image used in both versions
- `README.md`: This documentation file

## Technical Details

- Built with SDL3 (latest version)
- Uses hardware-accelerated rendering
- Features custom advanced particle system with trails and glow
- Implements dynamic lighting simulation system
- Includes weather effect system with realistic movement
- Implements smooth camera following with interpolation and screen shake
- Utilizes proper bounds checking and collision detection
- Advanced rendering techniques for glow and atmospheric effects

## Game Progression

1. The player starts at the center of the beautifully rendered mystical world
2. Navigate to each glowing, pulsing objective marker scattered throughout the world
3. The God's Eye constantly watches with stunning glow and aura effects, following your movement
4. Complete all objectives to win the game
5. Advanced mystical particles, weather, lighting, and visual effects enhance the gorgeous atmosphere

## Customization

You can customize the game by:
- Adding more objectives in the `create_objective()` calls
- Modifying particle effects in the `create_particle()` function
- Adjusting lighting in the `create_light()` function 
- Changing weather effects in the `create_weather()` function
- Adjusting game parameters like speed, world size, etc.
- Replacing the eye texture with your own image (maintain the same filename)

## Enhanced Visual Features

### Lighting Effects
- Pulsing light sources throughout the world
- Simulated glow effects around game elements
- Dynamic lighting that responds to game events

### Particle Systems
- Glowing particle trails behind the player
- Enhanced particle physics with rotation
- Pulsing glow effects on particles
- Celebration particle bursts at objectives

### Atmospheric Effects
- Mystical weather system with floating particles
- Gradient background for depth
- Aura effects around the God's Eye
- Screen shake for impact feedback

### Advanced Rendering
- Glow and aura effects on objectives
- Smooth animation and transitions
- Enhanced visual feedback for player actions
- Beautiful color schemes and visual harmony

Enjoy the breathtakingingly beautiful mystical experience of being watched by the ever-present, stunningly rendered God's Eye!