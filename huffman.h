//
//  huffman.h
//  huffmann2
//
//  Created by Jonathan Coulon on 01/01/17.
//  Copyright (c) 2017 a. All rights reserved.
//

#ifndef huffmann2_huffman_h
#define huffmann2_huffman_h


typedef struct node_t {
	struct node_t *left, *right;
	int freq;
	char c;
} *node;

node new_node(int freq, char c, node a, node b);
void qinsert(node n);
node qremove();
void build_code(node n, char *s, int len);
void writeKey(const char *s);
void init(const char *s);
void encode(const char *s, char *out);
void decode(const char *s, node t);
void binaryConvert(const char *buf, char* binstr);
void stringConvert( const char* binstr, char *buf, int length );
void clearData(void);
void buildTree(void);
void writeText(void);
void readText(void);


#endif
