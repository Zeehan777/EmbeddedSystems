#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);
    return width * height * 3;
}

/* Open files in binary mode */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image   = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }

    return e_success;
}

/* Validate arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
        encInfo->src_image_fname = argv[2];
    else
        return e_failure;

    if(strstr(argv[3], ".txt") != NULL)
        encInfo->secret_fname = argv[3];
    else
        return e_failure;

    if(argv[4] != NULL)
        encInfo->stego_image_fname = argv[4];
    else
        encInfo->stego_image_fname = "default.bmp";

    return e_success;
}

/* File size */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

/* Capacity check */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if(encInfo->image_capacity > 16+32+32+encInfo->size_secret_file*8)
        return e_success;
    else
        return e_failure;
}

/* Copy BMP header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char str[54];
    rewind(fptr_src_image);
    fread(str, 54, 1, fptr_src_image);
    fwrite(str, 54, 1, fptr_dest_image);
    return e_success;
}

/* Encode helpers */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> i) & 1);
    return e_success;
}

Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for(int i = 0; i < size; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image(magic_string, strlen(magic_string), encInfo);
    return e_success;
}

Status encode_size_to_lsb(int size, EncodeInfo *encInfo)
{
    char str[32];
    fread(str, 32, 1, encInfo->fptr_src_image);
    for(int i = 0; i < 32; i++)
        str[i] = (str[i] & 0xFE) | ((size >> i) & 1);
    fwrite(str, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    return encode_size_to_lsb(size, encInfo);
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    return encode_data_to_image(file_extn, strlen(file_extn), encInfo);
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    return encode_size_to_lsb(file_size, encInfo);
}

/* FIXED: use fread instead of fgets */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char ch;
    while (fread(&ch, 1, 1, encInfo->fptr_secret) > 0)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Copy remaining image data */
Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    int size = 54 + encInfo->image_capacity - ftell(encInfo->fptr_src_image);
    char rem_data[size];
    fread(rem_data, size, 1, encInfo->fptr_src_image);
    fwrite(rem_data, size, 1, encInfo->fptr_stego_image);
    return e_success;
}

/* Main encoding routine */
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf("INFO: Files are opened sucessfully\n");
        if(check_capacity(encInfo) == e_success)
        {
            printf("INFO: Secret data can fit in given image file\n");
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                printf("INFO: copied bmp header sucessfully\n");
                if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    printf("Encoded magic string sucessfully\n");
                    strcpy(encInfo->extn_secret_file, strchr(encInfo->secret_fname, '.'));
                    printf("%s\n", encInfo->extn_secret_file);
                    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)
                    {
                        printf("Encoded secret file extn size sucessfully\n");
                        if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            printf("Encoded secret file extn successfully\n");
                            if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                printf("Encoded secret file size successfully\n");
                                if(encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("Encoded secret file data successfully\n");
                                    if(copy_remaining_img_data(encInfo) == e_success)
                                    {
                                        printf("Copied remaining data successfully\n");
                                    }
                                    else
                                    {
                                        printf("Failed to copy remaining data\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("Failed to encode secret file data\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("Failed to encode secret file size\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("Failed to encode secret file extn\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Failed to encode secret file extn size\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Failed to encode magic string\n");
                    return e_failure;
                }
            }
            else
            {
                printf("ERROR: Failed to copy bmp header\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR: Secret data cannot fit in the given image\n");
            return e_failure;
        }
    }
    else
    {
        printf("ERROR: Failed to open files\n");
        return e_failure;
    }
    return e_success;
}