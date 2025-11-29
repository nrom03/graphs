#ifndef __GRAPH_DATA_H__
#define __GRAPH_DATA_H__

#include <stdbool.h>

#include "parseInput.h"

typedef enum graphtype
{
	UNDIRECTED, // 0
	DIRECTED 	// 1
}GRAPH_TYPE;

typedef enum representationType
{
	MATRIX, // 0
	LIST, 	// 1
	AUTO	// 2 -> will determine the representation based off of the sparsity of the graph
}REPRESENTATION_TYPE;

typedef union representation representation;
typedef struct graph graph;
typedef struct vertexEnumeration vertexEnumeration;

struct vertexEnumeration
{
	char vertexName; // already made my comment on why this is lame but its fine for now
	int value;
};

union representation
{
	int* adjacencyList;
	int** adjacencyMatrix;
};

/* ------------------------
 * List representation:
 * Directed Graph,
 * Nodes:
 * a,a
 * c,a
 * b,b
 * d,b
 * c,c
 * c,d
 * a,d
 * d,d
 *
 * a -> a, d
 * b -> b
 * c -> a, c, d
 * d -> b, d
 *
 * ------------------------*/

/* ------------------------
 *  Matrix representation:
 * Directed Graph,
 * Nodes:
 * a,a
 * c,a
 * b,b
 * d,b
 * c,c
 * c,d
 * a,d
 * d,d
 *
 * a	b	c	d
 * _______________
 * |1 | 0 | 1 | 0 | a
 * |0 | 1 | 0 | 1 | b
 * |0 | 0 | 1 | 1 | c
 * |1 | 0 | 0 | 1 | d
 *
 * ------------------------ */
struct graph
{
	GRAPH_TYPE type;
	REPRESENTATION_TYPE representationType;

	unsigned int numVertices;
	unsigned int numEdges;

	representation* graphRepresentation;

	STATUS (*setGraphType)(graph* this, char* token);
	STATUS (*setGraphRepresentation)(graph* this, char* defaultRepresentation);
	STATUS (*setGraphEdges)(graph* this, char* token);

	inputs* graphInputs; // keep around the fields used to populate the graph
};

STATUS setupAdjacencyList(graph* g, char* nodeFile, vertexEnumeration* enumerationTable);
STATUS setupAdjacencyMatrix(graph* g, char* nodeFile, vertexEnumeration* enumerationTable);
void determineDynamicGraphRepresentation(graph* g, char* nodeFile);
STATUS processNodeLine(char* line, graph* g, bool usingWeights, vertexEnumeration* enumerationTable);
bool determineDoctrine(char* nodeLine);
STATUS setGraphType(graph* this, char* token);
STATUS setGraphRepresentation(graph* this, char* token);
STATUS setGraphEdges(graph* this, char* token);

#endif//__GRAPH_DATA_H__
