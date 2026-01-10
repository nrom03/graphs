#ifndef __PARSE_INPUT_H__
#define __PARSE_INPUT_H__

#include <stdbool.h>

#include "types.h"
#include "graphData.h"

int countNumVertices(inputs* inputStructure);
STATUS scanFile(char* inputFile, graph* graphToPopulate);

#endif//__PARSE_INPUT_H__
