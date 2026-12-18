/*
 * update_key.c  The mod's update key: what makes the game's UPDATE NOW trust a download.
 *
 * The key has two halves. The SECRET half signs a download; only the mod's owner has it (and the owner's GitHub
 * secret UPDATE_SIGNING_KEY, for the automatic builds). The PUBLIC half is built into the game, in
 * ports/port/dist/update_key.pub, and can only check a signature, not make one.
 *
 *   update_key sign FILE      writes FILE.sig, with the secret half read from the variable UPDATE_SIGNING_KEY
 *   update_key check FILE PUB checks FILE.sig against the public half in the file PUB
 *   (Windows, no words)       makes a new key: the secret half is saved in Documents\MvC2 Update Key and copied,
 *                             the public half goes into the mod's folder beside this program's
 *
 * Build: gcc -O2 -Iports/port/ext/monocypher mod/update_key.c ports/port/ext/monocypher/monocypher.c -o update_key
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "monocypher.h"

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#endif

/* 64 hex digits into 32 bytes, 128 into 64 */
static int from_hex(const char* s, unsigned char* out, int n) {
    int i;
    unsigned v;
    for (i = 0; i < n; i++) {
        if (strspn(s + i * 2, "0123456789abcdef") < 2 || sscanf(s + i * 2, "%2x", &v) != 1) {
            return 0;
        }
        out[i] = (unsigned char)v;
    }
    return 1;
}

static void to_hex(const unsigned char* in, int n, char* out) {
    int i;
    for (i = 0; i < n; i++) {
        sprintf(out + i * 2, "%02x", in[i]);
    }
}

/* both halves from the secret one, which is 32 random bytes */
static void halves(const unsigned char seed[32], unsigned char secret[64], unsigned char pub[32]) {
    unsigned char s[32];
    memcpy(s, seed, 32);
    crypto_eddsa_key_pair(secret, pub, s);      /* wipes s */
}

static unsigned char* whole_file(const char* path, size_t* n) {
    FILE* f = fopen(path, "rb");
    unsigned char* b;
    long len;
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    fseek(f, 0, SEEK_SET);
    b = calloc(1, (size_t)len + 1);             /* one more: a 0 at the end, for text */
    if (b != NULL && fread(b, 1, (size_t)len, f) != (size_t)len) {
        free(b);
        b = NULL;
    }
    fclose(f);
    *n = (size_t)len;
    return b;
}

/* what gets signed, exactly as the game's update_install.c puts it together: a label, the file's name, its hash */
static size_t message(const char* path, unsigned char* msg, size_t size) {
    unsigned char hash[64], *data;
    const char* name = strrchr(path, '/') != NULL ? strrchr(path, '/') + 1 : path;
    size_t n, len;
    if ((data = whole_file(path, &n)) == NULL) {
        fprintf(stderr, "%s can't be read\n", path);
        exit(1);
    }
    crypto_blake2b(hash, 64, data, n);
    free(data);
    len = (size_t)snprintf((char*)msg, size - 64, "mvc2-update\n%s\n", name);
    if (len >= size - 64) {
        fprintf(stderr, "the name is too long\n");
        exit(1);
    }
    memcpy(msg + len, hash, 64);
    return len + 64;
}

static int sign(const char* path) {
    const char* key = getenv("UPDATE_SIGNING_KEY");
    unsigned char seed[32], secret[64], pub[32], sig[64], msg[200];
    char hex[129], out[1024];
    size_t len;
    FILE* f;
    if (key == NULL || strspn(key, "0123456789abcdef") != 64 || !from_hex(key, seed, 32)) {
        fprintf(stderr, "UPDATE_SIGNING_KEY isn't set to the 64 letters and numbers of the key\n");
        return 1;
    }
    halves(seed, secret, pub);
    len = message(path, msg, sizeof msg);
    crypto_eddsa_sign(sig, secret, msg, len);
    crypto_wipe(secret, sizeof secret);
    crypto_wipe(seed, sizeof seed);
    to_hex(sig, 64, hex);
    snprintf(out, sizeof out, "%s.sig", path);
    if ((f = fopen(out, "wb")) == NULL || fprintf(f, "%s\n", hex) < 0 || fclose(f) != 0) {
        fprintf(stderr, "%s can't be written\n", out);
        return 1;
    }
    return 0;
}

static int check(const char* path, const char* pub_path) {
    unsigned char pub[32], sig[64], msg[200], *pub_text, *sig_text;
    char sig_path[1024];
    size_t n, len;
    snprintf(sig_path, sizeof sig_path, "%s.sig", path);
    pub_text = whole_file(pub_path, &n);
    sig_text = whole_file(sig_path, &n);
    if (pub_text == NULL || sig_text == NULL || !from_hex((char*)pub_text, pub, 32) || !from_hex((char*)sig_text, sig, 64)) {
        fprintf(stderr, "the key or the signature can't be read\n");
        return 1;
    }
    len = message(path, msg, sizeof msg);
    if (crypto_eddsa_check(sig, pub, msg, len) != 0) {
        fprintf(stderr, "The signature doesn't fit the key in the game: UPDATE_SIGNING_KEY and update_key.pub are not two halves of one key\n");
        return 1;
    }
    printf("signed, and the game will accept it\n");
    return 0;
}

#ifdef _WIN32
static int copy_text(const char* text) {
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, strlen(text) + 1);
    if (h == NULL || !OpenClipboard(NULL)) {
        return 0;
    }
    strcpy(GlobalLock(h), text);
    GlobalUnlock(h);
    EmptyClipboard();
    SetClipboardData(CF_TEXT, h);
    CloseClipboard();
    return 1;
}

static int make(void) {
    unsigned char seed[32], secret[64], pub[32], *old;
    char hex[65], pub_hex[65], dir[MAX_PATH], file[MAX_PATH + 40], here[MAX_PATH], pub_path[MAX_PATH + 80], said[1200];
    const char* title = "MvC2 Mediums Mod: update key";
    size_t n;
    FILE* f;
    snprintf(dir, sizeof dir, "%s\\Documents\\MvC2 Update Key", getenv("USERPROFILE") != NULL ? getenv("USERPROFILE") : ".");
    snprintf(file, sizeof file, "%s\\SECRET KEY - never share.txt", dir);
    GetModuleFileNameA(NULL, here, sizeof here);
    if (strrchr(here, '\\') != NULL) {
        *strrchr(here, '\\') = 0;
    }
    snprintf(pub_path, sizeof pub_path, "%s\\..\\mvc2-mediums-mod\\ports\\port\\dist\\update_key.pub", here);
    if (GetFileAttributesA(pub_path) == INVALID_FILE_ATTRIBUTES) {
        MessageBoxA(NULL, "The mod's folder (mvc2-mediums-mod) isn't next to this program's folder. Nothing was made.", title, MB_ICONERROR);
        return 1;
    }
    if ((old = whole_file(file, &n)) != NULL) {     /* made before: the same one again, never a second */
        if (n < 64 || !from_hex((char*)old, seed, 32)) {
            MessageBoxA(NULL, "There's a key file already, but it can't be read. Nothing was changed.", title, MB_ICONERROR);
            return 1;
        }
        free(old);
    } else {
        if (GetFileAttributesA(file) != INVALID_FILE_ATTRIBUTES ||
            BCryptGenRandom(NULL, seed, 32, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
            MessageBoxA(NULL, "The key couldn't be made. Nothing was changed.", title, MB_ICONERROR);
            return 1;
        }
        to_hex(seed, 32, hex);
        snprintf(said, sizeof said, "%s\\Documents", getenv("USERPROFILE") != NULL ? getenv("USERPROFILE") : ".");
        CreateDirectoryA(said, NULL);
        CreateDirectoryA(dir, NULL);
        if ((f = fopen(file, "wb")) == NULL || fprintf(f, "%s", hex) != 64 || fclose(f) != 0) {
            MessageBoxA(NULL, "The key couldn't be saved. Nothing was changed.", title, MB_ICONERROR);
            return 1;
        }
    }
    to_hex(seed, 32, hex);
    halves(seed, secret, pub);
    to_hex(pub, 32, pub_hex);
    if ((f = fopen(pub_path, "wb")) == NULL || fprintf(f, "%s\n", pub_hex) != 65 || fclose(f) != 0) {
        MessageBoxA(NULL, "The public half couldn't be written into the mod's folder. Close GitHub Desktop and run this again.", title, MB_ICONERROR);
        return 1;
    }
    snprintf(said, sizeof said,
             "Your key is ready, and the secret half is %s\n\nPaste it into GitHub as the secret named UPDATE_SIGNING_KEY.\n\n"
             "It's also saved in:\n%s\n\nKeep that file, and never share it or put it in the mod's folder. Run this again if you need to copy it again.",
             copy_text(hex) ? "COPIED." : "in the file below.", file);
    MessageBoxA(NULL, said, title, MB_ICONINFORMATION);
    crypto_wipe(secret, sizeof secret);
    crypto_wipe(seed, sizeof seed);
    return 0;
}
#endif

int main(int argc, char** argv) {
    if (argc == 3 && strcmp(argv[1], "sign") == 0) {
        return sign(argv[2]);
    }
    if (argc == 4 && strcmp(argv[1], "check") == 0) {
        return check(argv[2], argv[3]);
    }
#ifdef _WIN32
    if (argc == 1) {
        return make();
    }
#endif
    fprintf(stderr, "update_key sign FILE | update_key check FILE PUB\n");
    return 1;
}
