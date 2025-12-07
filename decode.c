#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* ---------------- Open Image ---------------- */
Status open_image_file(DecodeInfo *decInfo)
{
    printf(" Opening required files...\n");
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (!decInfo->fptr_stego_image)
    {
        printf(" Error: Failed to open the image file: %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    printf(" Opened image file : %s\n", decInfo->stego_image_fname);
    return e_success;
}

/* ---------------- Close File ---------------- */
void close_decode_files(DecodeInfo *decInfo)
{
    printf(" Closing all opened files...\n");
    int a = 0;
    if (decInfo->fptr_stego_image && fclose(decInfo->fptr_stego_image) == 0)
    {
        printf(" Closed image file: %s\n", decInfo->stego_image_fname);
        decInfo->fptr_stego_image = NULL;
        a = 1;
    }
    if (decInfo->fptr_secret && fclose(decInfo->fptr_secret) == 0)
    {
        printf(" Closed secret output file : %s\n", decInfo->secret_fname);
        decInfo->fptr_secret = NULL;
        a = 1;
    }
    if (a)
        printf(" Opened Files closed successfully\n\n");
    else
        printf(" No decode files were open to close\n");
}

/* ---------------- Read and Validate ---------------- */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_secret = NULL;
    printf(" Validating decoding arguments...\n");
    char *bmp = strstr(argv[2], ".bmp");

    if (!(bmp && !strcmp(bmp, ".bmp")))
    {
        printf(" Error: Invalid stego image file. Expected .bmp\n");
        return e_failure;
    }
    decInfo->stego_image_fname = argv[2];
    if(!argv[3]) 
    {
        decInfo->secret_fname = "decode_secret";
    }
    else
    {
        char *ext = strrchr(argv[3], '.');
        if (ext)
        {
            printf(" Error: Do not include file extension in output filename\n");
            return e_failure;
        }
        decInfo->secret_fname = argv[3];
    }
    printf(" All decode arguments validated successfully!\n\n");
    return e_success;
}

/* ---------------- Decode Magic String ---------------- */
Status decode_magic_string(char *expected, DecodeInfo *decInfo)
{
    printf(" Decoding Magic String from image...\n");
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    int len = strlen(expected);
    char decoded[len + 1];
    Status s = decode_data_from_image(decoded, len, decInfo->fptr_stego_image, decInfo);

    if (s != e_success)
    {
        printf(" Error: Failed to decode magic string\n");
        return e_failure;
    }
    decoded[len] = '\0';
    if (strcmp(expected, decoded))
    {
        printf(" Error: Magic mismatch. Expected %s, found %s\n", expected, decoded);
        return e_failure;
    }
    return e_success;
}

/* ---------------- Decode Secret File Extn size ---------------- */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    printf(" Decoding secret file extension size...\n");
    char buf[32];

    if (fread(buf, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf(" Error reading image\n");
        return e_failure;
    }
    if (decode_int_to_lsb(size, buf) != e_success)
    {
        printf(" Error decoding extension size\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Decode Secret File Extn ---------------- */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf(" Decoding secret file extension...\n");
    char ext[decInfo->size_secret_file_extn + 1];

    if (decode_data_from_image(ext, decInfo->size_secret_file_extn, decInfo->fptr_stego_image, decInfo) != e_success)
    {
        return e_failure;
    }
    ext[decInfo->size_secret_file_extn] = '\0';
    strcpy(decInfo->extn_secret_file, ext);
    int c = strcmp(decInfo->secret_fname, "decode_secret") != 0;
    char filename[100];
    strcpy(filename, decInfo->secret_fname);
    strcat(filename, ext);
    decInfo->secret_fname = malloc(strlen(filename) + 1);
    strcpy(decInfo->secret_fname, filename);

    if (c)
        printf(" Created output file: %s\n", decInfo->secret_fname);
    else
        printf(" Using default output file: %s\n", decInfo->secret_fname);
    return e_success;
}

/* ---------------- Decode Secret File Size ---------------- */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf(" Decoding secret file size...\n");
    char buf[32];
    if (fread(buf, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf(" Failed reading size data\n");
        return e_failure;
    }
    if (decode_int_to_lsb(&(decInfo->decode_size_secret_file), buf) != e_success)
    {
        printf(" Failed decoding size\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Decode Secret File Data ---------------- */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf(" Decoding secret file data...\n");
    char *data = malloc(decInfo->decode_size_secret_file + 1);
    if (!data)
    {
        printf(" Memory error\n");
        return e_failure;
    }
    if (decode_data_from_image(data, decInfo->decode_size_secret_file, decInfo->fptr_stego_image, decInfo) != e_success)
    {
        free(data);
        return e_failure;
    }
    data[decInfo->decode_size_secret_file] = '\0';
    printf(" Opening output %s file\n", decInfo->secret_fname);
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w+");

    if (!decInfo->fptr_secret)
    {
        printf(" Failed to open output file\n");
        free(data);
        return e_failure;
    }
    fprintf(decInfo->fptr_secret, "%s", data);
    free(data);
    return e_success;
}

/* ---------------- Decode Data from Image ---------------- */
Status decode_data_from_image(char *data, int size, FILE *fptr, DecodeInfo *decInfo)
{
    char buf[8];
    for (int i = 0; i < size; i++)
    {
        if (fread(buf, 8, 1, fptr) != 1)
        {
            printf(" Failed reading image\n");
            return e_failure;
        }
        if (decode_lsb_to_byte(&data[i], buf) != e_success)
        {
            printf(" Failed decoding byte\n");
            return e_failure;
        }
    }
    return e_success;
}
    /* ---------------- Decode Lsb to byte --------------------------*/
Status decode_lsb_to_byte(char *data, char *buf)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | (buf[i] & 1);
    }

    *data = ch;
    return e_success;
}
/* ---------------- Decode Int to Lsb---------------*/
Status decode_int_to_lsb(int *data, char *buf)
{
    int value = 0;
    for (int i = 0; i < 32; i++)
    {
        value = (value << 1) | (buf[i] & 1);
    }
    *data = value;
    return e_success;
}
/* ---------------- Decoding ---------------*/
Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n## DECODING OPERATION STARTED ##\n\n");

    if (open_image_file(decInfo) != e_success)
    {
        printf(" Error: Failed to open stego image file\n");
        return e_failure;
    }
    printf(" Image file opened successfully\n\n");
    if (decode_magic_string(MAGIC_STRING, decInfo) != e_success)
    {
        printf(" Error: Magic string decoding failed\n");
        return e_failure;
    }
    printf(" Magic string decoded successfully\n\n");
    if (decode_secret_file_extn_size(&(decInfo->size_secret_file_extn), decInfo) != e_success)
    {
        printf(" Error: Failed to decode secret file extension size\n");
        return e_failure;
    }
    printf(" Secret file extension size decoded successfully\n\n");
    if (decode_secret_file_extn(decInfo) != e_success)
    {
        printf(" Error: Failed to decode secret file extension\n");
        return e_failure;
    }
    printf(" Secret file extension decoded successfully\n\n");

    if (decode_secret_file_size(decInfo) != e_success)
    {
        printf(" Error: Failed to decode secret file size\n");
        return e_failure;
    }
    printf(" Secret file size decoded successfully\n\n");

    if (decode_secret_file_data(decInfo) != e_success)
    {
        printf(" Error: Failed to decode secret file data\n");
        return e_failure;
    }
    printf(" Secret file data decoded successfully\n\n");
    return e_success;
}

/* ---------------- Display----------------*/
Status display_decoded_message(DecodeInfo *decInfo)
{
    char choice, ch;
    printf(" Do you want to view the decoded message? (y/n): ");

    while (scanf(" %c", &choice) == 1)
    {
        if (choice == 'y' || choice == 'Y')
        {
            decInfo->fptr_secret = fopen(decInfo->secret_fname, "r");
            rewind(decInfo->fptr_secret);
            printf("\nDecoded Message is :\n");
            while (fread(&ch, 1, 1, decInfo->fptr_secret) == 1)
                putchar(ch);

            printf("\n");
            fclose(decInfo->fptr_secret);
            return e_success;
        }
        else if (choice == 'n' || choice == 'N')
        {
            printf(" Message not displayed.\n");
            return e_success;
        }
        printf(" Invalid choice. Enter y or n: ");
    }
    return e_failure;
}
