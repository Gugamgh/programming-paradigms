#include "rsg.h"

using namespace std;

void ExpandSymbol(const string& symbol,
                  const Grammar& grammar,
                  RandomGenerator& random,
                  vector<string>& output) {
                    if (grammar.find(symbol) == grammar.end()) {
                      output.push_back(symbol);
                    } else {
                      const Definition& definition = grammar.at(symbol);
                      const Production& production = definition.getRandomProduction(random);
                      for (const string& phrase : production) {
                        ExpandSymbol(phrase, grammar, random, output);
                      }
                    }
}
