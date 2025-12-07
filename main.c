// Name : Sai Dheeraj Reddy Bobba
// Date : 17 - 11 -2025
//Batch : ECEP 25021E

//Description :
/*
Steganography is the technique of hiding secret information inside a cover medium, 
such that the presence of the hidden data remains undetectable to human perception.
In this project, image-based steganography is implemented using the Least Significant Bit (LSB) method, 
which embeds secret data inside the pixel values of a digital image.

The main objective of this project is to securely hide a text message inside a BMP image ,
without altering the visible appearance of the image. 
This is achieved by modifying only the least significant bits of the RGB pixel values, 
since changes in these bits do not significantly affect the visual quality of the image.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo;
    DecodeInfo decodeInfo;

    if (argc < 2)
    {
        fprintf(stderr, " Usage:\n");
        fprintf(stderr, "   To encode : %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
        fprintf(stderr, "   To decode : %s -d <stego_image.bmp> [optional output_file]\n", argv[0]);
        return 0;
    }
    OperationType op_type = check_operation_type(argv);

    if (op_type == e_encode)
    {
        if (argc >= 4 && argc <= 5)
        {
            if (read_and_validate_encode_args(argv, &encodeInfo) == e_success)
            {
                if (do_encoding(&encodeInfo) == e_success)
                {
                    printf("\n Hidden data encoded into the image successfully!\n");
                    printf(" ENCODING COMPLETED — FILE READY FOR DELIVERY \n");
                    printf("_________________________________________________________\n");
                }
                else
                {
                    fprintf(stderr, " ERROR: Failed to perform encoding\n");
                    return e_failure;
                }
            }
            else
            {
                fprintf(stderr, " ERROR: Validation of encoding arguments failed\n");
                return e_failure;
            }
        }
        else
        {
            fprintf(stderr, " ERROR: Invalid number of arguments for encoding\n");
            fprintf(stderr, " Usage: %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
            return e_failure;
        }
    }
    else if (op_type == e_decode)
    {
        if (argc >= 3 && argc <= 4)
        {
            if (read_and_validate_decode_args(argv, &decodeInfo) == e_success)
            {
                if (do_decoding(&decodeInfo) == e_success)
                {
                    close_decode_files(&decodeInfo);
                    printf("\n Hidden data successfully extracted from the image!\n");
                    printf("  DECODING COMPLETED — DATA RECOVERED SUCCESSFULLY \n");
                    printf("_________________________________________________________\n");

                    /* ask user to view file */
                    display_decoded_message(&decodeInfo);
                }
                else
                {
                    close_decode_files(&decodeInfo);
                    fprintf(stderr, " ERROR: Failed to perform decoding\n");
                    return e_failure;
                }
            }
            else
            {
                fprintf(stderr, " ERROR: Validation of decoding arguments failed\n");
                return e_failure;
            }
        }
        else
        {
            fprintf(stderr, " ERROR: Invalid number of arguments for decoding\n");
            fprintf(stderr, " Usage: %s -d <stego_image.bmp> [optional output.txt]\n", argv[0]);
            return e_failure;
        }
    }
    else
    {
        fprintf(stderr, " ERROR: Unsupported operation\n");
        fprintf(stderr, "  Use -e for encoding or -d for decoding\n");
        fprintf(stderr, " Usage:\n");
        fprintf(stderr, "   To encode : %s -e <input.bmp> <secret.txt|.c|.sh> [optional output.bmp]\n", argv[0]);
        fprintf(stderr, "   To decode : %s -d <stego_image.bmp> [optional output_file]\n", argv[0]);
        return e_failure;
    }

    return 0;
}
