#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"

int main(int argc , char *argv[])
{
    EncodeInfo E1;
    DecodeInfo D1;

    int ret = check_operation_type(argv);
    if(ret == e_encode)
    {
        printf("Selected Encoding\n");
        if(read_and_validate_encode_args(argv, &E1) == e_success)
        {
            printf("INFO : Read and validate encode arg is success\n");
            if(do_encoding(&E1) == e_success)
            {
                printf("Encoding is success\n");
            }
            else
            {
                printf("Failed to encode\n");
                return 0;
            }
        }
        else
        {
            printf("ERROR : Read and validate encode arg is failed\n");
            return 0;
        }
    }
    else if(ret == e_decode)
    {
        printf("Selected Decoding\n");
        if(read_and_validate_decode_args(argv, &D1) == e_success)
        {
            printf("INFO : Read and validate decode arg is success\n");
            if(do_decoding(&D1) == e_success)
            {
                printf("Decoding is success\n");
            }
            else
            {
                printf("Failed to decode\n");
                return 0;
            }
        }
        else
        {
            printf("ERROR : Read and validate decode arg is failed\n");
            return 0;
        }
    }
    else
    {
        printf("Invalid Option\n");
        printf("Usage:\nFor encoding : ./stego -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("For Decoding : ./stego -d stego.bmp output.txt\n");
    }
    return 0;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if(strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}