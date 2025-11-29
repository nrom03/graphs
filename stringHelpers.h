#ifndef __STRING_HELPERS_H__
#define __STRING_HELPERS_H__

bool isBlankLine(char* line);
bool isCommentedLine(char *line);
bool getTokenValue(char* line, const char* tokenToFind, char** tokenValue);

int getIntegerFromString(char* line); // TODO: this should be something smarter where it returns a union or something of int and double. Or maybe just default it to double? - future revision
#endif//__STRING_HELPERS_H__
