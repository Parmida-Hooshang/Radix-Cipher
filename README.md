# Radix Cipher

### 🔐 Overview
*This project implements a block-based file encryption and decryption system that works based on an integer key.*

### 🧠 The Algorithm
We know that each file is stored as binary data. Computers show the content of a file based on their interpretation of the bits. Suppose I take 32-bit blocks of this binary data and interpret each block as an integer. From this vantage point, any file is simply a sequence of integers. Consequently, if I alter these integers, the original content will be a secret to anyone without the key to revert the process. <br>
One interesting method to alter an integer is related to its representation in different bases. More specifically, we can write $n$ in base $k$ as:

$$n = a_{n}k^n + a_{n-1}k^{n-1} + ... + a_1k + a_0$$  $$0\le a_i<k$$

We can encrypt an integer by changing $a_i$ to $b_i$ in a reversible way. One way to achieve this is to use an *Affine Cipher*.

$$ b_i \equiv \gamma a_i + \beta \mod k$$  $$ gcd(\gamma , k) = 1 $$

And to retrieve the original integer:

$$ a_i \equiv \gamma^{-1} ( b_i - \beta) \mod k$$

In the context of this project, we have $\beta = \lfloor k/2 \rfloor$ and $\gamma = k - 1$, taking advantage of the fact that $gcd(k, k-1) = 1$. <br>

An intriguing point to notice is that although the input block is 32 bits long, the crypto block is not necessarily 32 bits. In fact, depending on the key, it might be longer. In the following sections, I will explain how the code handles this scenario.

### 🛠️ Usage

```
g++ -o .\src\main.exe .\src\main.cpp .\src\encryption.cpp .\src\decryption.cpp .\src\affine.cpp .\src\file_handling.cpp
.\src\main.exe <KEY> <SOURCE_PATH> <DESTINATION_PATH> <OPERATION>
```

|Field|Purpose|
|--|--|
|KEY| The encryption key, the base|
|SOURCE_PATH| The path to the file on which an operation will be performed|
|DESTINATION_PATH| The result will be written here|
|OPERATION| $0$ for encryption, $1$ for decryption|


### 🧰 Assets
Several functions have been developed to cover the mathematical operations we need to perform on bits or integers and file handling.
#### 📐 `affine.cpp`
- `num_to_coefs`: Responsible for calculating the coefficients $a_i$ when representing in base $KEY$
- `coefs_to_num`: Calculates the integer a set of coefficients represents in base $KEY$
- `affine_coefs_encrypt`: Encrypts a set of coefficients using an Affine Cipher
- `affine_coefs_decrypt`: Decrypts a set of coefficients using an Affine Cipher

#### 📃 `file_handling.cpp`
- `add_to_buffer_and_write`: Adds an integer to a buffer of bits and writes as many bytes as the buffer now contains to prevent the buffer from getting too large.

- `commit_buffer`: This function is called when we have finished reading data. There may be some bits left after we write as many bytes as we can, since the overall number of bits may not be divisible by $8$. Here, we append some $0$ bits to the end of the buffer to make it byte-aligned and then we write the remaining data to the file.

### 🔒 Encryption
This function is responsible for reading 32-bit blocks, converting them to coefficients, encrypting the coefficients, and converting the result back to bits. <br>

I previously mentioned that the crypto block might be longer than 32 bits. It's easy to notice that we can obtain the maximum block length using the following relation:

$$ d = \lceil  log_k(2^{32} - 1)\rceil \approx \lceil log_k(2^{32}) \rceil$$

$$ length = \lceil log_2(k^d - 1)\rceil \approx \lceil log_2(k^d) \rceil $$

In fact, the crypto block might not even be divisible by $8$ (byte size); therefore, we may not be able to write a block as soon as it's ready. We need to keep the encrypted bits in a buffer until we can split them into bytes.<br>

Additionally, there might be some bytes left in the file after we split it into 32-bit blocks, as we know that the file size is not necessarily divisible by 4 bytes. However, our algorithm relies on 32-bit blocks. Hence, we introduce a padding technique. We append a $1$ bit followed by as many $0$ bits as we need to form a 32-bit block. When decrypting the last block, we will be careful to remove the padding before writing data.


### 🔓 Decryption
The challenge here is to read crypto blocks that are not byte-aligned. Having calculated the crypto block size, the code reads bytes until it has read at least that many bits. If the current block is not the last block, which contains padding, we extract the crypto block and decrypt it: we derive the coefficients, decrypt them, and derive the original bits. On the other hand, if we're dealing with the final block, we need to remove the padding after we derive the bits. `remove_padding` takes care of that by removing any trailing $0$ bits and a single $1$ bit. We always assume that there exists padding at the end of the file.


### 🗝️ Examples
A funny idea to test this code is to give the executable file as an input, encrypt it, decrypt it, and use the resulting executable to encrypt and decrypt another file, for instance, an image:

```
g++ -o .\src\main.exe .\src\main.cpp .\src\encryption.cpp .\src\decryption.cpp .\src\affine.cpp .\src\file_handling.cpp

.\src\main.exe 25 .\testcases\RadixCipher.exe .\testcases\crypto_RadixCipher.bin 0
.\src\main.exe 25 .\testcases\crypto_RadixCipher.bin .\testcases\decrypted_RadixCipher.exe 1

.\testcases\RadixCipher.exe 17 .\testcases\image.png .\testcases\crypto_image.bin 0
.\testcases\RadixCipher.exe 17 .\testcases\crypto_image.bin .\testcases\decrypted_image.png 1
```

You can now take a look at `.\testcases\decrypted_image.png` and see the decrypted image :D
