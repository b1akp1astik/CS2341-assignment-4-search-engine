#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "../utils/porter2_stemmer/porter2_stemmer.h"
#include "../utils/stop_words.h"
#include "../utils/json_article.h"
#include "../utils/rapidjson/document.h"
#include "../utils/rapidjson/istreamwrapper.h"

namespace utils {

    void toLower(std::string &s);

    void strip(std::string &s);

    void clean(std::string &s);

    void cleanSpec(std::string &s);


}

#endif // UTILS_H