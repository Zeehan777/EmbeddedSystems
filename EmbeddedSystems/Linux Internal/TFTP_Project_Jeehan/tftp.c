/*###############################################################################################
 *
 *           Author         : Jeehan Sanglikar
 *           Date           : 21-08-2026
 *           File           : tftp.c
 *           Descriptions   : TFTP packet creation and extraction
 *           Objective      : Create, parse and validate TFTP packets
 *
###############################################################################################*/

#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>

#include "tftp.h"


/*
 * Read a NULL terminated string from a TFTP packet.
 */
static int get_string(const char *buffer,
                      int length,
                      int *offset,
                      char *output,
                      int capacity)
{
    int start;
    int size;


    if (buffer == NULL ||
        offset == NULL ||
        output == NULL ||
        capacity <= 0 ||
        length <= 0 ||
        *offset < 0 ||
        *offset >= length)
    {
        return -1;
    }


    start = *offset;


    while (*offset < length &&
           buffer[*offset] != '\0')
    {
        (*offset)++;
    }


    /*
     * No NULL terminator found.
     */
    if (*offset >= length)
    {
        return -1;
    }


    size = *offset - start;


    /*
     * Need one extra byte for '\0'.
     */
    if (size >= capacity)
    {
        return -1;
    }


    memcpy(output,
           buffer + start,
           (size_t)size);


    output[size] = '\0';


    /*
     * Skip NULL terminator.
     */
    (*offset)++;


    return 0;
}


/*
 * Extract opcode from packet.
 */
void packet_extract_opcode(packetbuffer_t *buffer,
                           packet_t *packet)
{
    unsigned short value;


    if (buffer == NULL ||
        packet == NULL)
    {
        return;
    }


    memcpy(&value,
           buffer,
           sizeof(value));


    packet->opcode = ntohs(value);
}


/*
 * Parse a complete TFTP packet.
 */
int packet_parse(packetbuffer_t *buffer,
                 int length,
                 packet_t *packet)
{
    if (buffer == NULL ||
        packet == NULL ||
        length < 2 ||
        length > PACKETSIZE)
    {
        return -1;
    }


    memset(packet,
           0,
           sizeof(*packet));


    packet_extract_opcode(buffer,
                          packet);


    switch (packet->opcode)
    {
        case OPCODE_RRQ:
            packet_parse_rq(buffer,
                            length,
                            packet);
            break;


        case OPCODE_WRQ:
            packet_parse_rq(buffer,
                            length,
                            packet);
            break;


        case OPCODE_DATA:
            packet_parse_data(buffer,
                              length,
                              packet);
            break;


        case OPCODE_ACK:
            packet_parse_ack(buffer,
                             length,
                             packet);
            break;


        case OPCODE_ERROR:
            packet_parse_error(buffer,
                               length,
                               packet);
            break;


        default:
            return -1;
    }


    if (packet->opcode == 0)
    {
        return -1;
    }


    return 0;
}


/*
 * Parse RRQ / WRQ packet.
 *
 * Format:
 *
 *   2 bytes opcode
 *   filename
 *   1 byte NULL
 *   mode
 *   1 byte NULL
 */
void packet_parse_rq(packetbuffer_t *buffer,
                     int length,
                     packet_t *packet)
{
    int offset = 2;


    if (get_string(buffer,
                   length,
                   &offset,
                   packet->filename,
                   sizeof(packet->filename)) < 0)
    {
        packet->opcode = 0;
        return;
    }


    if (get_string(buffer,
                   length,
                   &offset,
                   packet->mode,
                   sizeof(packet->mode)) < 0)
    {
        packet->opcode = 0;
        return;
    }


    /*
     * Only filename and mode are expected.
     */
    if (offset > length)
    {
        packet->opcode = 0;
    }
}


/*
 * Parse DATA packet.
 *
 * Format:
 *
 *   2 bytes opcode
 *   2 bytes block number
 *   0-512 bytes data
 */
void packet_parse_data(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet)
{
    unsigned short value;


    if (length < 4 ||
        length > PACKETSIZE)
    {
        packet->opcode = 0;
        return;
    }


    memcpy(&value,
           buffer + 2,
           sizeof(value));


    packet->blocknum = ntohs(value);


    packet->data_length = length - 4;


    if (packet->data_length > BLIMIT)
    {
        packet->opcode = 0;
        return;
    }


    if (packet->data_length > 0)
    {
        memcpy(packet->data,
               buffer + 4,
               (size_t)packet->data_length);
    }
}


/*
 * Parse ACK packet.
 *
 * Format:
 *
 *   2 bytes opcode
 *   2 bytes block number
 */
void packet_parse_ack(packetbuffer_t *buffer,
                      int length,
                      packet_t *packet)
{
    unsigned short value;


    if (length != 4)
    {
        packet->opcode = 0;
        return;
    }


    memcpy(&value,
           buffer + 2,
           sizeof(value));


    packet->blocknum = ntohs(value);
}


/*
 * Parse ERROR packet.
 *
 * Format:
 *
 *   2 bytes opcode
 *   2 bytes error code
 *   error message
 *   NULL
 */
void packet_parse_error(packetbuffer_t *buffer,
                        int length,
                        packet_t *packet)
{
    unsigned short value;
    int offset = 4;


    if (length < 5)
    {
        packet->opcode = 0;
        return;
    }


    memcpy(&value,
           buffer + 2,
           sizeof(value));


    packet->ecode = ntohs(value);


    if (get_string(buffer,
                   length,
                   &offset,
                   packet->estring,
                   sizeof(packet->estring)) < 0)
    {
        packet->opcode = 0;
        return;
    }


    packet->estring_length =
        (int)strlen(packet->estring);
}


/*
 * Append data to a packet.
 */
packetbuffer_t *append_to_packet(packetbuffer_t *packet,
                                 int *offset,
                                 const void *data,
                                 int length)
{
    if (packet == NULL ||
        offset == NULL ||
        data == NULL ||
        length < 0 ||
        *offset < 0 ||
        *offset + length > PACKETSIZE)
    {
        return NULL;
    }


    memcpy(packet + *offset,
           data,
           (size_t)length);


    *offset += length;


    return packet;
}


/*
 * Form RRQ / WRQ packet.
 */
static int form_request(packetbuffer_t *buffer,
                        int opcode,
                        const char *filename,
                        const char *mode)
{
    unsigned short op;
    int offset = 0;


    if (buffer == NULL ||
        filename == NULL ||
        mode == NULL)
    {
        return -1;
    }


    /*
     * opcode + filename NULL + mode NULL
     */
    if (strlen(filename) +
        strlen(mode) +
        4 > PACKETSIZE)
    {
        return -1;
    }


    memset(buffer,
           0,
           PACKETSIZE);


    op = htons((unsigned short)opcode);


    if (append_to_packet(buffer,
                         &offset,
                         &op,
                         2) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         filename,
                         (int)strlen(filename) + 1) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         mode,
                         (int)strlen(mode) + 1) == NULL)
    {
        return -1;
    }


    return offset;
}


/*
 * Form RRQ packet.
 */
int packet_form_rrq(packetbuffer_t *buffer,
                    const char *filename,
                    const char *mode)
{
    return form_request(buffer,
                        OPCODE_RRQ,
                        filename,
                        mode);
}


/*
 * Form WRQ packet.
 */
int packet_form_wrq(packetbuffer_t *buffer,
                    const char *filename,
                    const char *mode)
{
    return form_request(buffer,
                        OPCODE_WRQ,
                        filename,
                        mode);
}


/*
 * Form DATA packet.
 */
int packet_form_data(packetbuffer_t *buffer,
                     bnum_t block,
                     const char *data,
                     int length)
{
    unsigned short opcode;
    unsigned short block_number;

    int offset = 0;


    if (buffer == NULL ||
        data == NULL ||
        length < 0 ||
        length > BLIMIT)
    {
        return -1;
    }


    memset(buffer,
           0,
           PACKETSIZE);


    opcode = htons(OPCODE_DATA);
    block_number = htons(block);


    if (append_to_packet(buffer,
                         &offset,
                         &opcode,
                         2) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         &block_number,
                         2) == NULL)
    {
        return -1;
    }


    if (length > 0)
    {
        if (append_to_packet(buffer,
                             &offset,
                             data,
                             length) == NULL)
        {
            return -1;
        }
    }


    return offset;
}


/*
 * Form ACK packet.
 */
int packet_form_ack(packetbuffer_t *buffer,
                    bnum_t block)
{
    unsigned short opcode;
    unsigned short block_number;

    int offset = 0;


    if (buffer == NULL)
    {
        return -1;
    }


    memset(buffer,
           0,
           PACKETSIZE);


    opcode = htons(OPCODE_ACK);
    block_number = htons(block);


    if (append_to_packet(buffer,
                         &offset,
                         &opcode,
                         2) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         &block_number,
                         2) == NULL)
    {
        return -1;
    }


    return offset;
}


/*
 * Form ERROR packet.
 */
int packet_form_error(packetbuffer_t *buffer,
                      ecode_t error_code,
                      const char *message)
{
    unsigned short opcode;
    unsigned short code;

    int offset = 0;


    if (buffer == NULL ||
        message == NULL)
    {
        return -1;
    }


    /*
     * opcode + error code + message + NULL
     */
    if (strlen(message) + 5 > PACKETSIZE)
    {
        return -1;
    }


    memset(buffer,
           0,
           PACKETSIZE);


    opcode = htons(OPCODE_ERROR);
    code = htons(error_code);


    if (append_to_packet(buffer,
                         &offset,
                         &opcode,
                         2) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         &code,
                         2) == NULL)
    {
        return -1;
    }


    if (append_to_packet(buffer,
                         &offset,
                         message,
                         (int)strlen(message) + 1) == NULL)
    {
        return -1;
    }


    return offset;
}


/*
 * Free packet.
 *
 * No dynamic memory is currently used.
 */
void packet_free(packetbuffer_t *packet)
{
    (void)packet;
}


/*
 * Receive RRQ.
 */
int packet_receive_rrq(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet)
{
    if (packet_parse(buffer,
                     length,
                     packet) < 0)
    {
        return -1;
    }


    return packet->opcode == OPCODE_RRQ ? 0 : -1;
}


/*
 * Receive WRQ.
 */
int packet_receive_wrq(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet)
{
    if (packet_parse(buffer,
                     length,
                     packet) < 0)
    {
        return -1;
    }


    return packet->opcode == OPCODE_WRQ ? 0 : -1;
}


/*
 * Receive DATA.
 */
int packet_receive_data(packetbuffer_t *buffer,
                        int length,
                        packet_t *packet)
{
    if (packet_parse(buffer,
                     length,
                     packet) < 0)
    {
        return -1;
    }


    return packet->opcode == OPCODE_DATA ? 0 : -1;
}


/*
 * Receive ACK.
 */
int packet_receive_ack(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet)
{
    if (packet_parse(buffer,
                     length,
                     packet) < 0)
    {
        return -1;
    }


    return packet->opcode == OPCODE_ACK ? 0 : -1;
}


/*
 * Receive ERROR.
 */
int packet_receive_error(packetbuffer_t *buffer,
                         int length,
                         packet_t *packet)
{
    if (packet_parse(buffer,
                     length,
                     packet) < 0)
    {
        return -1;
    }


    return packet->opcode == OPCODE_ERROR ? 0 : -1;
}


/*
 * Check invalid packet.
 */
int packet_receive_invalid(packetbuffer_t *buffer,
                           int length,
                           packet_t *packet)
{
    if (buffer == NULL ||
        packet == NULL ||
        length < 2 ||
        length > PACKETSIZE)
    {
        return -1;
    }


    return packet_parse(buffer,
                        length,
                        packet) == 0 ? -1 : 0;
}