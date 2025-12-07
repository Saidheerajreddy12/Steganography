#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* ---------------- Check operation ---------------- */
OperationType check_operation_type(char *argv[])
{
    if (!argv[1])
    {
        return e_unsupported;
    }
    if (!strcmp(argv[1], "-e"))
    {
        return e_encode;
    }
    if (!strcmp(argv[1], "-d"))
    {
        return e_decode;
    }
    return e_unsupported;
}

/* ---------------- Read and Validate ---------------- */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_stego_image = NULL;
    printf(" Validating encoding arguments...\n");

    /* Validate source image (.bmp) */
    if (!argv[2])
    {
        fprintf(stderr, " Invalid source image file. Must be .bmp\n");
        return e_failure;
    }
    char *bmp = strstr(argv[2], ".bmp");
    if (bmp && !strcmp(bmp, ".bmp"))
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        fprintf(stderr, " Invalid source image file. Must be .bmp\n");
        return e_failure;
    }

    /* Validate secret file and extension */
    if (!argv[3])
    {
        fprintf(stderr, " Secret file not specified\n");
        return e_failure;
    }
    char *ext = strrchr(argv[3], '.');
    if (ext && (!strcmp(ext, ".c") || !strcmp(ext, ".sh") || !strcmp(ext, ".txt")))
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ext);
    }
    else
    {
        fprintf(stderr, " Invalid secret file extension (.txt/.c/.sh only)\n");
        return e_failure;
    }

    /* Validate stego output file */
    if (!argv[4])
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        char *out = strstr(argv[4], ".bmp");
        if (out && !strcmp(out, ".bmp"))
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            fprintf(stderr, " Invalid output file. Must be .bmp\n");
            return e_failure;
        }
    }
    printf(" All encode arguments validated successfully!\n\n");
    return e_success;
}

/* ---------------- Get file size ---------------- */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

/* ---------------- Check Capacity ---------------- */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    int required = 54 + ((strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + get_file_size(encInfo->fptr_secret)) * 8);

    return (encInfo->image_capacity >= required) ? e_success : e_failure;
}

/* ---------------- Copy header bmp ---------------- */
Status copy_bmp_header(FILE *src, FILE *dest)
{
    rewind(src);
    char header[54];
    if (fread(header, 54, 1, src) != 1)
    {
        fprintf(stderr, "Error: Error reading BMP header\n");
        return e_failure;
    }

    if (fwrite(header, 54, 1, dest) != 1)
    {
        fprintf(stderr, "Error: Error writing BMP header\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Encode byte to Lsb ---------------- */
Status encode_byte_to_lsb(char data, char *buf)
{
    for (int i = 0; i < 8; i++)
    {
        buf[i] = (buf[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }
    return e_success;
}

Status encode_int_to_lsb(int data, char *buf)
{
    for (int i = 0; i < 32; i++)
    {
        buf[i] = (buf[i] & 0xFE) | ((data >> (31 - i)) & 1);
    }
    return e_success;
}

/* ---------------- Encode data to image ---------------- */
Status encode_data_to_image(const char *data, int size, FILE *src, FILE *dest)
{
    char buf[8];
    for (int i = 0; i < size; i++)
    {
        if (fread(buf, 8, 1, src) != 1)
        {
            fprintf(stderr, "Error: Error reading image\n");
            return e_failure;
        }
        if (encode_byte_to_lsb(data[i], buf) != e_success)
        {
            return e_failure;
        }
        if (fwrite(buf, 8, 1, dest) != 1)
        {
            fprintf(stderr, "Error: Error writing image\n");
            return e_failure;
        }
    }
    return e_success;
}

/* ---------------- Encode Magic String ---------------- */
Status encode_magic_string(const char *magic, EncodeInfo *enc)
{
    return encode_data_to_image(magic, strlen(magic), enc->fptr_src_image, enc->fptr_stego_image);
}

/* ---------------- Secret File Ext ---------------- */
Status encode_secret_file_extn_size(int size, EncodeInfo *enc)
{
    char buf[32];

    if (fread(buf, 32, 1, enc->fptr_src_image) != 1)
    {
        fprintf(stderr, "Error: Error reading extn size\n");
        return e_failure;
    }
    if (encode_int_to_lsb(size, buf) != e_success)
    {
        return e_failure;
    }
    if (fwrite(buf, 32, 1, enc->fptr_stego_image) != 1)
    {
        fprintf(stderr, "Error: Error writing extn size\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Encode Scrt File Ext ---------------- */
Status encode_secret_file_extn(const char *ext, EncodeInfo *enc)
{
    return encode_data_to_image(ext, strlen(ext), enc->fptr_src_image, enc->fptr_stego_image);
}

/* ---------------- Secret File Size ---------------- */
Status encode_secret_file_size(int size, EncodeInfo *enc)
{
    enc->size_secret_file = size;
    char buf[32];

    if (fread(buf, 32, 1, enc->fptr_src_image) != 1)
    {
        fprintf(stderr, "Error: Error reading size\n");
        return e_failure;
    }
    if (encode_int_to_lsb(size, buf) != e_success)
    {
        return e_failure;
    }
    if (fwrite(buf, 32, 1, enc->fptr_stego_image) != 1)
    {
        fprintf(stderr, "Error: Error writing size\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Secret File Data ---------------- */
Status encode_secret_file_data(EncodeInfo *enc)
{
    if (fseek(enc->fptr_secret, 0, SEEK_SET) != 0)
    {
        fprintf(stderr, "Error: Failed to seek in secret file\n");
        return e_failure;
    }
    char *buf = malloc(enc->size_secret_file + 1);
    if (!buf)
    {
        fprintf(stderr, "Memory error\n");
        return e_failure;
    }
    if (fread(buf, enc->size_secret_file, 1, enc->fptr_secret) != 1)
    {
        fprintf(stderr, "Error: Secret read error\n");
        free(buf);
        return e_failure;
    }
    buf[enc->size_secret_file] = '\0';                            /* null-terminate if needed for encode_data_to_image */
    Status s = encode_data_to_image(buf, enc->size_secret_file, enc->fptr_src_image, enc->fptr_stego_image);
    free(buf);
    return s;
}

/* ---------------- Copy ---------------- */
Status copy_remaining_img_data(EncodeInfo *enc)
{
    char ch;
    while (fread(&ch, 1, 1, enc->fptr_src_image) == 1)
    {
        if (fwrite(&ch, 1, 1, enc->fptr_stego_image) != 1)
        {
            fprintf(stderr, "Error: Write error\n");
            return e_failure;
        }
    }
    if (ferror(enc->fptr_src_image))
    {
        fprintf(stderr, "Error: Failed to read remaining image data\n");
        return e_failure;
    }
    return e_success;
}

/* ---------------- Do Encoding ---------------- */
Status do_encoding(EncodeInfo *enc)
{
    printf("## ENCODING OPERATION STARTED ##\n\n");

    if (open_files(enc) != e_success)
    {
        fprintf(stderr, "File open error\n");
        return e_failure;
    }
    printf(" Files opened\n\n");
    if (check_capacity(enc) != e_success)
    {
        fprintf(stderr, "Capacity insufficient!\n");
        return e_failure;
    }
    if (copy_bmp_header(enc->fptr_src_image, enc->fptr_stego_image) != e_success)
    {
        return e_failure;
    }
    if (encode_magic_string(MAGIC_STRING, enc) != e_success)
    {
        return e_failure;
    }
    if (encode_secret_file_extn_size(strlen(enc->extn_secret_file), enc) != e_success)
    {
        return e_failure;
    }
    if (encode_secret_file_extn(enc->extn_secret_file, enc) != e_success) 
    {
        return e_failure;
    }
    if (encode_secret_file_size(get_file_size(enc->fptr_secret), enc) != e_success) 
    {
        return e_failure;
    }
    if (encode_secret_file_data(enc) != e_success) 
    {
        return e_failure;
    }
    if (copy_remaining_img_data(enc) != e_success) 
    {
        return e_failure;
    }
    return e_success;
}
