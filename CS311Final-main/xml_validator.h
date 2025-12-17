#ifndef XML_VALIDATOR_H
#define XML_VALIDATOR_H

#include <string>
#include <vector>

using namespace std;

vector<string> tokenizeXML(const string& xml);

bool validateXML(const string& xml, bool debug = true);

bool isMatchingPair(char open, char close);
string traceXMLValidation(const string& xml);
string traceRNAValidation(const string& s);

#endif