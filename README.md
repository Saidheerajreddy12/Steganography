# 🔐 LSB Image Steganography – Encoding & Decoding

This project implements **Least Significant Bit (LSB) Image Steganography** in C, enabling secure storage and retrieval of confidential data inside BMP images without affecting image quality.

---

## 📌 Features

- 🔹 Encode any `.txt`, `.c`, or `.sh` file inside a BMP image
- 🔹 Recover the exact file from the stego image during decoding
- 🔹 High security using Magic String validation
- 🔹 Capacity check to avoid overflow before encoding
- 🔹 Clean and modular design with proper logging & error handling
- 🔹 Command line support:
  - `-e` → Encoding
  - `-d` → Decoding

---

## ⚙️ Tech Stack

| Component | Technology |
|------------|------------|
| Language | C |
| Concepts | File Handling, Bitwise Operations, Strings, Pointers, BMP Headers |

---

## 🧠 How It Works

| Operation | Input | Output |
|------------|--------|---------|
| Encoding | BMP Image + Secret File | Stego BMP Image |
| Decoding | Stego BMP Image | Original Secret File |

LSB encoding modifies only the least significant bit of pixel data, keeping visible image quality unchanged.

---

## 📂 Project Structure

```text
LSB-Image-Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── types.h
└── README.md
```

---

## 🚀 Usage

### 🔸 Encoding

```bash
./stego -e <input_image.bmp> <secret_file.txt/c/sh> [output_image.bmp]
```

Example:

```bash
./stego -e sample.bmp secret.txt hide.bmp
```

---

### 🔸 Decoding

```bash
./stego -d <stego_image.bmp> [output_filename]
```

Example:

```bash
./stego -d hide.bmp output
```

---

## 📌 Logs Preview

```text
INFO: Opening required files
INFO: ## Encoding Procedure Started ##
INFO: Encode Magic String Signature
INFO: Encoding Secret File Extension Size
INFO: Encoding Secret File Extension
INFO: Encoding Secret File Size
INFO: Encoding Secret File Data
INFO: ## Encoding Done Successfully ##
```

---
## 🎯 Key Concepts Demonstrated

- File Handling
- Bitwise Operations
- Data Hiding Techniques
- BMP Image Processing
- Command Line Arguments
- Memory Management using Pointers
- Information Security Fundamentals

---

## 📎 Future Enhancements

- ✔ Support for JPG/PNG Images
- ✔ GUI Interface
- ✔ Password-Based Protection
- ✔ AES Encryption Before Encoding
- ✔ Multiple File Embedding

---

## 👨‍💻 Author

**Sai Dheeraj Reddy**

- Embedded Systems & Software Developer
- C | C++ | Embedded C | Linux
- GitHub: https://github.com/Saidheerajreddy12
- LinkedIn: https://www.linkedin.com/in/sai-dheeraj-reddy-bobba-a19863316

---

⭐ If you found this project useful, consider giving it a star.
