#include "ProbabilityTable.h"
#include "esp_random.h"
#include "esp_log.h"

template <typename T>
ProbabilityTable<T>::ProbabilityTable(std::vector<std::tuple<float, T>> distribution) {
    this->distribution = distribution;
}

template <typename T>
T ProbabilityTable<T>::sample() {
    float p = (float)(esp_random()) / (float)(UINT32_MAX);

    float cumulative_p = 0;

    for (int i = 0; i < distribution.size(); i++) {
        float p_i = std::get<0>(distribution[i]);

        if (p >= cumulative_p && p <= cumulative_p + p_i) {
            return std::get<1>(distribution[i]);
        }

        cumulative_p += p_i;
    }

    /* if the probabilities don't align up return value 0 */
    return std::get<1>(distribution[0]);
}


/* defined types */
template class ProbabilityTable<uint8_t>;
template class ProbabilityTable<uint16_t>;