#ifndef __GRAPH_DATA_H__
#define __GRAPH_DATA_H__

#include <stdbool.h>

#include "types.h"
#include "parseInput.h"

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

graph* initializeGraph(void);
STATUS setupAdjacencyList(graph* g, char* nodeFile, vertexEnumeration* enumerationTable);
STATUS setupAdjacencyMatrix(graph* g, char* nodeFile, vertexEnumeration* enumerationTable);
void determineDynamicGraphRepresentation(graph* g, char* nodeFile);
STATUS processNodeLine(char* line, graph* g, bool usingWeights, vertexEnumeration* enumerationTable);
bool determineDoctrine(char* nodeLine);
STATUS setGraphType(graph* this, char* token);
STATUS setGraphRepresentation(graph* this, char* token);
STATUS setGraphEdges(graph* this, char* token);

#endif//__GRAPH_DATA_H__
