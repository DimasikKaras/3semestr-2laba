#ifndef INC_123_SET_H
#define INC_123_SET_H

#include <string>
#include <vector>

struct Set;

Set* createSet();
void destroySet(Set* set);
bool setAdd(Set* set,const std::string& key);
bool setDel(Set* set, const std::string& key);
std::tuple<bool, std::string, std::string> setAt(Set* set, const std::string& key);
void prinSet(Set* set);
std::vector<std::string> setGetAllElements(Set* set);


#endif //INC_123_SET_H
