# Contributing to Mini-Shell

Thank you for your interest in contributing to Mini-Shell! This document provides guidelines and instructions for contributing.

## Code of Conduct

- Be respectful and inclusive
- Focus on constructive feedback
- Help others learn and improve

## How to Contribute

### Reporting Bugs

1. Check if the bug has already been reported in Issues
2. If not, create a new issue with:
   - Clear, descriptive title
   - Detailed description of the bug
   - Steps to reproduce
   - Expected vs actual behavior
   - System information (OS, compiler version)

### Suggesting Enhancements

1. Use Issues to suggest new features
2. Provide clear description of the enhancement
3. Explain the use case and benefits
4. Include code examples if applicable

### Submitting Pull Requests

1. Fork the repository
2. Create a branch: `git checkout -b feature/your-feature-name`
3. Make your changes
4. Test thoroughly
5. Commit with clear messages: `git commit -m "Add feature: description"`
6. Push to your fork: `git push origin feature/your-feature-name`
7. Submit a Pull Request with:
   - Clear description of changes
   - Reference to related issues
   - Test results

## Coding Standards

- Follow K&R C style conventions
- Use meaningful variable names
- Add comments for complex logic
- Keep functions focused and small
- Test your code before submitting

## Building and Testing

```bash
# Build the project
make clean
make

# Run tests
make test

# Check for memory leaks (if valgrind available)
valgrind ./minishell
```

## Documentation

- Update README.md if changing functionality
- Add comments to complex code sections
- Document new functions in headers
- Keep documentation up-to-date

## Commit Messages

Use clear, descriptive commit messages:
- `Add feature: description`
- `Fix bug: description`
- `Refactor: description`
- `Update docs: description`

## Review Process

Pull requests will be reviewed for:
- Code quality and style
- Test coverage
- Documentation
- Potential issues

## Questions?

Feel free to open an issue with the `question` label for clarification.

Thank you for contributing! 🎉
