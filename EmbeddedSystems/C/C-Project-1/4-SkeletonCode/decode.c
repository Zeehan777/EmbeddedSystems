#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp")) 
        decInfo->stego_image_fname = argv[2];
    else 
        return e_failure;

    decInfo->output_fname = (argv[3] ? argv[3] : "output.txt");
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[strlen(MAGIC_STRING)+1];
    for (int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        char ch = 0;
        for (int j = 0; j < 8; j++)
            ch |= (decInfo->image_data[j] & 1) << j;
        buffer[i] = ch;
        printf("Decoded magic char: %c (0x%02X)\n", ch, ch); // DEBUG
    }
    buffer[strlen(MAGIC_STRING)] = '\0';
    printf("Decoded magic string: %s\n", buffer); // DEBUG
    return (strcmp(buffer, MAGIC_STRING) == 0) ? e_success : e_failure;
}

int decode_size_from_lsb(FILE *fptr_stego_image)
{
    char buf[32];
    fread(buf, 32, 1, fptr_stego_image);
    int size = 0;
    for (int i = 0; i < 32; i++)
        size |= (buf[i] & 1) << i;
    return size;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    int size = decode_size_from_lsb(decInfo->fptr_stego_image);
    for (int i = 0; i < size; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        char ch = 0;
        for (int j = 0; j < 8; j++)
            ch |= (decInfo->image_data[j] & 1) << j;
        decInfo->extn_secret_file[i] = ch;
    }
    decInfo->extn_secret_file[size] = '\0';
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    decInfo->size_secret_file = decode_size_from_lsb(decInfo->fptr_stego_image);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if (!decInfo->fptr_output) return e_failure;

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        char ch = 0;
        for (int j = 0; j < 8; j++)
            ch |= (decInfo->image_data[j] & 1) << j;
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    fclose(decInfo->fptr_output);
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (!decInfo->fptr_stego_image) return e_failure;

    // Skip BMP header before decoding hidden data
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    if (decode_magic_string(decInfo) != e_success)
    {
        printf("ERROR: Magic string not found\n");
        return e_failure;
    }
    printf("INFO: Magic string validated\n");

    decode_secret_file_extn(decInfo);
    printf("INFO: Secret file extension = %s\n", decInfo->extn_secret_file);

    decode_secret_file_size(decInfo);
    printf("INFO: Secret file size = %ld bytes\n", decInfo->size_secret_file);

    if (decode_secret_file_data(decInfo) == e_success)
        printf("INFO: Secret file data decoded successfully\n");
    else
        return e_failure;

    return e_success;
}