# Changelog

All notable changes to the Playing with C: Rectangles Game project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2024-12-XX

### 🎉 Initial Release

#### Added
- **Core rectangle manipulation system** with create, move, and delete operations
- **Physics engine** with automatic gravity simulation
- **Advanced collision detection** for overlaps and lateral contacts
- **Visual ASCII display** with filled rectangle interiors and random IDs
- **Comprehensive unit testing framework** with 100% function coverage
- **Modular architecture** with clear separation of concerns across 5 modules
- **Professional build system** with multiple Makefile targets
- **Interactive command interface** with real-time feedback
- **Boundary validation** and robust error handling
- **Memory safety** features and bounds checking

#### Core Modules
- `main.c` - Program orchestration and entry point
- `controlo.c` - Physics engine and state management
- `visualizacao.c` - ASCII rendering and display system
- `analise.c` - Command parsing and user interaction
- `tests.c` - Comprehensive unit test suite
- `retangulos.h` - Public API definitions

#### Features
- **Rectangle Operations**: Create, move left/right, delete
- **Physics Simulation**: Automatic gravity with realistic falling
- **Collision Systems**: Overlap prevention and lateral contact detection
- **Visual Feedback**: ASCII art with borders, fills, and unique IDs
- **Quality Assurance**: Unit tests for all critical functions
- **User Experience**: Multiple operation modes (demo, interactive, testing)

#### Technical Specifications
- Language: ANSI C (C99 standard)
- Maximum rectangles: 10 concurrent objects
- Coordinate system: 80×25 grid with (1,1) origin
- ID system: Random integers 0-9 with collision avoidance
- Memory management: Stack-based allocation

#### Development Tools
- **Build System**: Professional Makefile with debug/release modes
- **Testing**: Automated unit tests with memory checking
- **Quality**: Static analysis integration (cppcheck)
- **Documentation**: Comprehensive README and inline comments

---

## Planned Features for Future Releases

### [1.1.0] - Planned
- **Enhanced Graphics**: Color support for different rectangle types
- **Save/Load**: Persistent world state functionality
- **Animation**: Smooth movement transitions
- **Sound Effects**: Audio feedback for actions
- **Multi-level**: Different gravity strengths and world sizes

### [1.2.0] - Planned
- **Network Play**: Multi-user rectangle manipulation
- **Scripting**: Batch command execution from files
- **Performance**: Optimized collision detection algorithms
- **Plugins**: Modular extension system

### [2.0.0] - Future Vision
- **3D Mode**: Extension to three-dimensional space
- **Physics Engine**: Advanced physics with rotation and momentum
- **GUI Interface**: Graphical user interface option
- **Game Modes**: Puzzle challenges and competitive scenarios

---

## Contributing

When contributing to this project, please:

1. Update the changelog for any notable changes
2. Follow semantic versioning for releases
3. Ensure all unit tests pass
4. Add tests for new functionality
5. Update documentation as needed

---

## Notes

- This project started as a university assignment for Programming Laboratory course
- Focus on learning C programming concepts through practical application
- Emphasis on professional development practices and code quality
- Designed to showcase modular programming and testing methodologies