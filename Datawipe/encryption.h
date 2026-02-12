#ifndef AESUTILS_H
#define AESUTILS_H

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

namespace AESUtils {

// Initialize OpenSSL (call once at program start)
inline void initOpenSSL() {
    ERR_load_crypto_strings();
    OpenSSL_add_all_algorithms();
}

// Handle OpenSSL errors
inline void handleErrors() {
    ERR_print_errors_fp(stderr);
    exit(1);
}

// Generate cryptographically secure random bytes
inline std::vector<unsigned char> generateRandomBytes(int size) {
    std::vector<unsigned char> buf(size);
    if (1 != RAND_bytes(buf.data(), size)) handleErrors();
    return buf;
}

// AES-256-CBC Encryption
inline std::vector<unsigned char> encrypt(
    const std::vector<unsigned char>& plaintext,
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& iv
    ) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) handleErrors();

    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key.data(), iv.data()))
        handleErrors();

    std::vector<unsigned char> ciphertext(plaintext.size() + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
    int len = 0, ciphertext_len = 0;

    if (1 != EVP_EncryptUpdate(ctx, ciphertext.data(), &len, plaintext.data(), plaintext.size()))
        handleErrors();
    ciphertext_len = len;

    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len))
        handleErrors();
    ciphertext_len += len;

    ciphertext.resize(ciphertext_len);
    EVP_CIPHER_CTX_free(ctx);
    return ciphertext;
}

// AES-256-CBC Decryption
inline std::vector<unsigned char> decrypt(
    const std::vector<unsigned char>& ciphertext,
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& iv
    ) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) handleErrors();

    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key.data(), iv.data()))
        handleErrors();

    std::vector<unsigned char> plaintext(ciphertext.size());
    int len = 0, plaintext_len = 0;

    if (1 != EVP_DecryptUpdate(ctx, plaintext.data(), &len, ciphertext.data(), ciphertext.size()))
        handleErrors();
    plaintext_len = len;

    if (1 != EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len))
        handleErrors();
    plaintext_len += len;

    plaintext.resize(plaintext_len);
    EVP_CIPHER_CTX_free(ctx);
    return plaintext;
}

// Helper to convert string to vector<unsigned char>
inline std::vector<unsigned char> strToVec(const std::string& s) {
    return std::vector<unsigned char>(s.begin(), s.end());
}

// Helper to convert vector<unsigned char> to string
inline std::string vecToStr(const std::vector<unsigned char>& v) {
    return std::string(v.begin(), v.end());
}

// Encrypt a file
inline void encryptFile(const std::string& inFile, const std::string& outFile,
                        const std::vector<unsigned char>& key,
                        const std::vector<unsigned char>& iv) {
    std::ifstream fin(inFile, std::ios::binary);
    std::ofstream fout(outFile, std::ios::binary);
    if (!fin || !fout) handleErrors();

    std::vector<unsigned char> buffer((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    auto ciphertext = encrypt(buffer, key, iv);
    fout.write(reinterpret_cast<char*>(ciphertext.data()), ciphertext.size());
}

// Decrypt a file
inline void decryptFile(const std::string& inFile, const std::string& outFile,
                        const std::vector<unsigned char>& key,
                        const std::vector<unsigned char>& iv) {
    std::ifstream fin(inFile, std::ios::binary);
    std::ofstream fout(outFile, std::ios::binary);
    if (!fin || !fout) handleErrors();

    std::vector<unsigned char> buffer((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    auto plaintext = decrypt(buffer, key, iv);
    fout.write(reinterpret_cast<char*>(plaintext.data()), plaintext.size());
}

} // namespace AESUtils

#endif // AESUTILS_H
