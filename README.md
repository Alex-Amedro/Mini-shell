# Mini-Shell

A lightweight shell implementation written in C with command parsing and execution capabilities.

## Technologies

- **Language**: C
- **Build**: Makefile (GCC)
- **Standard**: POSIX
- **Libraries**: Standard C Library (libc)

## Features

### Shell Core
- Command parsing and execution
- Built-in command support
- Input/output redirection
- Pipe support (basic)
- Command history tracking
- Error handling and signal management

### Supported Features
- Interactive command line interface
- Command tokenization and parsing
- Process creation and management
- Standard input/output handling
- Multiple command types (internal and external)

## Installation

### Dependencies

```bash
# Ubuntu/Debian
sudo apt-get install build-essential gcc

# Fedora
sudo dnf install gcc make

# macOS
brew install gcc make
```

### Build

```bash
# Compile the project
make

# Run the shell
./minishell

# Clean builds
make clean

# Rebuild
make rebuild
```

## Usage

### Running the Shell

```bash
./minishell
```

The shell provides an interactive prompt where you can:

1. Execute system commands
2. Use built-in commands
3. Chain commands with pipes
4. Redirect input/output
5. Run multiple commands sequentially

### Example Commands

```bash
$ ls -la
$ pwd
$ cd /path/to/directory
$ cat file.txt
$ echo "Hello World"
```

## Project Structure

```
.
├── src/
│   ├── minishell.c        # Main shell implementation
│   ├── readcmd.c          # Command reading and parsing
│   ├── test_readcmd.c     # Tests for command parsing
│   └── copier.c           # Utility functions
├── include/
│   └── readcmd.h          # Header for command parsing
├── Makefile               # Build configuration
├── docs/
│   ├── testcd/            # Test files
│   ├── tp6/               # Assignment materials
│   └── tube/              # Pipe-related implementations
└── README.md              # This file
```

## Makefile Commands

```bash
make          # Build the project
make clean    # Remove compiled objects
make rebuild  # Clean and rebuild
```

## Technical Details

### Command Parsing
The shell implements a complete command parsing system that handles:
- Argument tokenization
- Whitespace handling
- Command validation
- Error reporting

### Process Management
- Fork and exec system calls
- Process creation and termination
- Signal handling for interrupts

## Learning Outcomes

This project demonstrates understanding of:
- C programming fundamentals
- POSIX system calls
- Process management
- Command-line interface design
- Software architecture

## License

MIT License - see [LICENSE](LICENSE)

## Author

Alex Amedro

GitHub: [@Alex-Amedro](https://github.com/Alex-Amedro)
