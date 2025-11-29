#ifndef __PARSE_INPUT_H__
#define __PARSE_INPUT_H__

#include <stdbool.h>
#include "graphData.h"

// Need a structure to contain the graph inputs
typedef struct inputs inputs;
struct inputs
{
	char* nodeString; // comma separated list of all the nodes in the graph. Technically this is limited by the buffer size so it isn't dynamic at all
	char* graphType; // required parameter for the type of graph
	char* forceRepresentation; // This is optional, going to be using it until I add support to make this dynamic based off of the sparsity of the graph
	char* nodeFile; // required parameter - path to the file that contains the node structures
	vertexEnumeration* vertexEnumerations; // easy way to keep track of the ordering of the vertices as they were read in.
};

typedef enum parseStatus
{
	OK,	  // 0
	ERROR // 1
}STATUS;

int countNumVertices(inputs* inputStructure);
STATUS scanFile(char* inputFile, graph* graphToPopulate);

#endif//__PARSE_INPUT_H__
