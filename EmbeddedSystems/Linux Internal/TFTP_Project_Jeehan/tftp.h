#ifndef TFTP
#define TFTP

#define BLIMIT      512
#define PACKETSIZE  516

typedef unsigned short opcode_t;

#define OPCODE_RRQ   1
#define IS_RRQ(op)   ((op) == OPCODE_RRQ)

#define OPCODE_WRQ   2
#define IS_WRQ(op)   ((op) == OPCODE_WRQ)

#define OPCODE_DATA  3
#define IS_DATA(op)  ((op) == OPCODE_DATA)

#define OPCODE_ACK   4
#define IS_ACK(op)   ((op) == OPCODE_ACK)

#define OPCODE_ERROR 5
#define IS_ERROR(op) ((op) == OPCODE_ERROR)


typedef unsigned short ecode_t;

#define ECODE_NONE  8

#define ECODE_0     0
#define IS_ECODE_0(ec)  ((ec) == ECODE_0)
#define ESTRING_0   "Not defined, see error message(if any)."

#define ECODE_1     1
#define IS_ECODE_1(ec)  ((ec) == ECODE_1)
#define ESTRING_1   "File not found."

#define ECODE_2     2
#define IS_ECODE_2(ec)  ((ec) == ECODE_2)
#define ESTRING_2   "Access violation."

#define ECODE_3     3
#define IS_ECODE_3(ec)  ((ec) == ECODE_3)
#define ESTRING_3   "Disk full or allocation exceeded."

#define ECODE_4     4
#define IS_ECODE_4(ec)  ((ec) == ECODE_4)
#define ESTRING_4   "Illegal TFTP operation."

#define ECODE_5     5
#define IS_ECODE_5(ec)  ((ec) == ECODE_5)
#define ESTRING_5   "Unknown transfer ID."

#define ECODE_6     6
#define IS_ECODE_6(ec)  ((ec) == ECODE_6)

#define ECODE_7     7
#define IS_ECODE_7(ec)  ((ec) == ECODE_7)
#define ESTRING_7   "No such user."


#define MODE_NETASCII "netascii"
#define MODE_OCTET    "octet"
#define MODE_MAIL     "mail"


#define TIMEOUT       1
#define TIMEOUT_LIMIT 10


typedef unsigned short bnum_t;

typedef char packetbuffer_t;


typedef struct tftp_packet
{
    char filename[PACKETSIZE];

    opcode_t opcode;

    char mode[PACKETSIZE];

    char data[BLIMIT];

    int data_length;

    bnum_t blocknum;

    ecode_t ecode;

    char estring[PACKETSIZE];

    int estring_length;

} packet_t;


/* Packet Parsing */

int packet_parse(packetbuffer_t *buffer,
                 int length,
                 packet_t *packet);

void packet_extract_opcode(packetbuffer_t *buffer,
                           packet_t *packet);

void packet_parse_rq(packetbuffer_t *buffer,
                     int length,
                     packet_t *packet);

void packet_parse_data(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet);

void packet_parse_ack(packetbuffer_t *buffer,
                      int length,
                      packet_t *packet);

void packet_parse_error(packetbuffer_t *buffer,
                        int length,
                        packet_t *packet);


/* Packet Formation */

packetbuffer_t *append_to_packet(packetbuffer_t *packet,
                                 int *offset,
                                 const void *data,
                                 int length);

int packet_form_rrq(packetbuffer_t *buffer,
                    const char *filename,
                    const char *mode);

int packet_form_wrq(packetbuffer_t *buffer,
                    const char *filename,
                    const char *mode);

int packet_form_data(packetbuffer_t *buffer,
                     bnum_t block,
                     const char *data,
                     int length);

int packet_form_error(packetbuffer_t *buffer,
                      ecode_t error_code,
                      const char *message);

int packet_form_ack(packetbuffer_t *buffer,
                    bnum_t block);

void packet_free(packetbuffer_t *packet);


/* Packet Receipt */

int packet_receive_rrq(packetbuffer_t *buffer,
                        int length,
                        packet_t *packet);

int packet_receive_wrq(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet);

int packet_receive_data(packetbuffer_t *buffer,
                        int length,
                        packet_t *packet);

int packet_receive_ack(packetbuffer_t *buffer,
                       int length,
                       packet_t *packet);

int packet_receive_error(packetbuffer_t *buffer,
                         int length,
                         packet_t *packet);

int packet_receive_invalid(packetbuffer_t *buffer,
                           int length,
                           packet_t *packet);

#endif