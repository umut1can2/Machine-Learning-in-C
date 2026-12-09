# Machine Learning in C

I started this project to understand how Machine Learning actually works under the hood by building everything from scratch in C, no external libraries used at least for now.

## What I Added So Far
- Matrix Core for basic matrix math.
- Linear Regression via Batch Gradient Descent.

## Some useful notes when using Makefile
```bash
# Build and run main which is not added for now.
make run

# Run all tests
make test

# Run only specified test file (we have 2 for the moment)
make test matrix
make test linreg

# Inspect assembly output, especially this will be useful when optimizing functions, etc.
make asm matrix_mul

# Clean
make clean