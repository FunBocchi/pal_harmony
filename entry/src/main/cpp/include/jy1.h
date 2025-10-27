//
// Created on 2025/10/4.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_DARWING_JY1_H
#define PAL_DARWING_JY1_H
typedef struct _TreeNode
{
	unsigned char   value;
	unsigned char   leaf;
	unsigned short  level;
	unsigned int    weight;

	struct _TreeNode *parent;
	struct _TreeNode *left;
	struct _TreeNode *right;
} TreeNode;

typedef struct _TreeNodeList
{
	TreeNode *node;
	struct _TreeNodeList *next;
} TreeNodeList;

typedef struct _YJ_1_FILEHEADER
{
	unsigned int   Signature;          // 'YJ_1'
	unsigned int   UncompressedLength; // size before compression
	unsigned int   CompressedLength;   // size after compression
	unsigned short BlockCount;       // number of blocks
	unsigned char Unknown;
	unsigned char HuffmanTreeLength; // length of huffman tree
} YJ_1_FILEHEADER, *PYJ_1_FILEHEADER;

typedef struct _YJ_1_BLOCKHEADER
{
	unsigned short UncompressedLength; // maximum 0x4000
	unsigned short CompressedLength;   // including the header
	unsigned short LZSSRepeatTable[4];
	unsigned char LZSSOffsetCodeLengthTable[4];
	unsigned char LZSSRepeatCodeLengthTable[3];
	unsigned char CodeCountCodeLengthTable[3];
	unsigned char CodeCountTable[2];
} YJ_1_BLOCKHEADER, *PYJ_1_BLOCKHEADER;

static unsigned int get_bits(const void *, unsigned int *, unsigned int );
static unsigned short get_loop(const void *, unsigned int *, PYJ_1_BLOCKHEADER);
static unsigned short get_count(const void *, unsigned int *, PYJ_1_BLOCKHEADER);
int Decompress(void*, void*, int);
#endif // PAL_DARWING_JY1_H
