#include <stdint.h>
#include <stdio.h>
#include <climits>
#include <string>

#include <fuzzer/FuzzedDataProvider.h>
#include "Utils.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    std::string str = provider.ConsumeRandomLengthString();
    auto vec = provider.ConsumeBytes<char>(1);
    if (vec.size() == 0)
    {
        return 0;
    }
    char delim = vec.at(0);
    std::string delim_str(1, delim);

    fer::stringDelim(str, delim_str);

    return 0;
}
