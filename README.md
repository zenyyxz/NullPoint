# NullPoint: Educational Cryptographic Utility

NullPoint is a high-performance, cross-platform file encryption and recovery demonstration tool. It is designed to illustrate industrial-grade cryptographic implementation, low-level optimization using Assembly, and secure system programming practices in C++ and C.

## Educational Objectives
The primary goal of this project is to provide a transparent, "from-scratch" look at how modern encryption tools operate. It covers:
- **Hybrid Cryptosystem Design**: Combining the speed of symmetric encryption (AES) with the key-management benefits of asymmetric encryption (RSA).
- **Manual Primitive Implementation**: A custom BigInt library for RSA math and manual AES round implementations.
- **Hardware Acceleration**: Utilizing Intel/AMD `AES-NI` instructions via x86_64 Assembly for maximum performance.
- **Secure Memory Management**: Implementing "best-practice" wiping of sensitive key material from RAM.

## Architecture & Technology Stack
- **C++17**: Used for high-level orchestration, recursive directory traversal (`std::filesystem`), and robust file I/O.
- **C**: Used for the core cryptographic logic and BigInt arithmetic to ensure a small, efficient footprint.
- **Assembly (NASM)**: Provides hand-optimized implementations of AES rounds and CPU feature detection.
- **CMake**: A cross-platform build system supporting both Linux (GCC/Clang) and Windows (MSVC).

## Cryptographic Pipeline
1. **Symmetric Layer**: Every file is encrypted using a unique, randomly generated **AES-256** key in **GCM** (Galois/Counter Mode) to ensure both confidentiality and authenticity.
2. **Asymmetric Layer**: The unique AES key and its 96-bit nonce are encrypted using a **4096-bit RSA** public key.
3. **Storage**: The encrypted RSA block, IV, and GCM auth tag are stored in a custom header (`NULLPT1`) prepended to the ciphertext.

## Usage

### Build Instructions
```bash
mkdir build && cd build
cmake ..
make
```

### Command Line Interface
```text
Usage: ./NullPoint [options]
Options:
  --target <path>    Specify a directory to process (default: current)
  --dry-run          Simulate encryption without writing to disk
  --secure-wipe      Enable defensive memory wiping (zeros keys in RAM)
  --verbose          Display detailed cryptographic info (Keys, IVs, Tags)
  --help             Show help documentation
```

## Security Considerations
This tool is for **educational research only**. 
- **Key Wiping**: Use the `--secure-wipe` flag to see how security software prevents key recovery from memory dumps.
- **Simulations**: Always use `--dry-run` when testing your own directory traversal logic to avoid accidental data loss.

## License & Disclaimer
This project is intended for educational purposes only. The authors are not responsible for any misuse or damage caused by this software. Use it to learn how to defend and secure systems, not to cause harm.
