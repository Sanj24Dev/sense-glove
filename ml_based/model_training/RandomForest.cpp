#include "RandomForest.h"
int predict(float *x, float *confidence) {
    uint8_t votes[4] = { 0 };
    // tree #1
    if (x[0] <= 2983.0) {
        if (x[1] <= 2760.0) {
            if (x[2] <= 0.16499999910593033) {
                votes[1] += 1;
            }

            else {
                if (x[2] <= 0.8299999833106995) {
                    votes[0] += 1;
                }

                else {
                    if (x[2] <= 1.0149999856948853) {
                        votes[0] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }
            }
        }

        else {
            if (x[0] <= 2120.0) {
                if (x[0] <= 2021.5) {
                    votes[2] += 1;
                }

                else {
                    votes[0] += 1;
                }
            }

            else {
                if (x[0] <= 2518.5) {
                    if (x[2] <= 166.38999938964844) {
                        votes[3] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }

                else {
                    if (x[1] <= 3147.5) {
                        votes[3] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }
            }
        }
    }

    else {
        if (x[1] <= 2773.5) {
            if (x[0] <= 3060.0) {
                votes[1] += 1;
            }

            else {
                votes[1] += 1;
            }
        }

        else {
            votes[1] += 1;
        }
    }

    // tree #2
    if (x[2] <= 3.2149999141693115) {
        if (x[2] <= -3.1200000643730164) {
            if (x[2] <= -198.71500396728516) {
                votes[2] += 1;
            }

            else {
                if (x[2] <= -50.14500045776367) {
                    votes[2] += 1;
                }

                else {
                    votes[3] += 1;
                }
            }
        }

        else {
            if (x[1] <= 2125.5) {
                if (x[0] <= 2956.0) {
                    if (x[2] <= 1.8199999928474426) {
                        votes[0] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }

                else {
                    votes[1] += 1;
                }
            }

            else {
                if (x[2] <= 0.8600000143051147) {
                    if (x[2] <= 0.5700000077486038) {
                        votes[1] += 1;
                    }

                    else {
                        votes[1] += 1;
                    }
                }

                else {
                    if (x[1] <= 3129.5) {
                        votes[1] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }
            }
        }
    }

    else {
        if (x[0] <= 2143.0) {
            votes[2] += 1;
        }

        else {
            if (x[0] <= 2534.5) {
                if (x[0] <= 2324.5) {
                    if (x[0] <= 2203.5) {
                        votes[3] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }

                else {
                    votes[3] += 1;
                }
            }

            else {
                if (x[1] <= 3174.5) {
                    votes[3] += 1;
                }

                else {
                    if (x[0] <= 2949.5) {
                        votes[2] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }
            }
        }
    }

    // tree #3
    if (x[1] <= 2775.5) {
        if (x[1] <= 1963.0) {
            if (x[1] <= 1825.0) {
                if (x[0] <= 2468.5) {
                    votes[0] += 1;
                }

                else {
                    votes[1] += 1;
                }
            }

            else {
                votes[0] += 1;
            }
        }

        else {
            if (x[2] <= 1.050000011920929) {
                if (x[2] <= 0.699999988079071) {
                    if (x[2] <= 0.35999999940395355) {
                        votes[0] += 1;
                    }

                    else {
                        votes[1] += 1;
                    }
                }

                else {
                    if (x[1] <= 2526.5) {
                        votes[1] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }
            }

            else {
                if (x[0] <= 2196.0) {
                    votes[1] += 1;
                }

                else {
                    if (x[1] <= 2646.5) {
                        votes[1] += 1;
                    }

                    else {
                        votes[1] += 1;
                    }
                }
            }
        }
    }

    else {
        if (x[2] <= 96.72000122070312) {
            if (x[0] <= 2021.5) {
                votes[2] += 1;
            }

            else {
                if (x[1] <= 3131.5) {
                    if (x[0] <= 2456.0) {
                        votes[0] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }

                else {
                    if (x[1] <= 3224.0) {
                        votes[2] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }
            }
        }

        else {
            if (x[1] <= 3221.5) {
                votes[3] += 1;
            }

            else {
                if (x[2] <= 220.40999603271484) {
                    votes[2] += 1;
                }

                else {
                    votes[3] += 1;
                }
            }
        }
    }

    // tree #4
    if (x[2] <= 3.2149999141693115) {
        if (x[1] <= 3019.0) {
            if (x[0] <= 2798.0) {
                if (x[0] <= 2222.0) {
                    if (x[1] <= 1957.5) {
                        votes[0] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }

                else {
                    votes[0] += 1;
                }
            }

            else {
                if (x[0] <= 3096.0) {
                    if (x[1] <= 2578.0) {
                        votes[1] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }

                else {
                    votes[1] += 1;
                }
            }
        }

        else {
            if (x[2] <= -198.71500396728516) {
                votes[2] += 1;
            }

            else {
                if (x[0] <= 2113.0) {
                    votes[2] += 1;
                }

                else {
                    if (x[1] <= 3217.0) {
                        votes[3] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }
            }
        }
    }

    else {
        if (x[2] <= 168.52999877929688) {
            if (x[2] <= 37.53000068664551) {
                if (x[0] <= 2787.5) {
                    if (x[1] <= 3226.5) {
                        votes[3] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }

                else {
                    votes[2] += 1;
                }
            }

            else {
                if (x[2] <= 130.96499633789062) {
                    votes[2] += 1;
                }

                else {
                    votes[3] += 1;
                }
            }
        }

        else {
            votes[3] += 1;
        }
    }

    // tree #5
    if (x[2] <= 3.2149999141693115) {
        if (x[1] <= 3106.5) {
            if (x[0] <= 3003.0) {
                if (x[0] <= 2855.5) {
                    if (x[0] <= 2224.5) {
                        votes[0] += 1;
                    }

                    else {
                        votes[0] += 1;
                    }
                }

                else {
                    votes[0] += 1;
                }
            }

            else {
                if (x[0] <= 3111.5) {
                    votes[1] += 1;
                }

                else {
                    votes[1] += 1;
                }
            }
        }

        else {
            if (x[2] <= -198.71500396728516) {
                votes[2] += 1;
            }

            else {
                if (x[2] <= -10.869999885559082) {
                    if (x[2] <= -50.14500045776367) {
                        votes[3] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }

                else {
                    votes[2] += 1;
                }
            }
        }
    }

    else {
        if (x[0] <= 2143.0) {
            votes[2] += 1;
        }

        else {
            if (x[2] <= 49.94499969482422) {
                if (x[1] <= 3162.5) {
                    votes[3] += 1;
                }

                else {
                    if (x[2] <= 18.06999969482422) {
                        votes[3] += 1;
                    }

                    else {
                        votes[2] += 1;
                    }
                }
            }

            else {
                if (x[2] <= 193.125) {
                    if (x[0] <= 2483.5) {
                        votes[3] += 1;
                    }

                    else {
                        votes[3] += 1;
                    }
                }

                else {
                    votes[3] += 1;
                }
            }
        }
    }

    // return argmax of votes
    uint8_t classIdx = 0;
    float maxVotes = votes[0];

    for (uint8_t i = 1; i < 4; i++) {
        if (votes[i] > maxVotes) {
            classIdx = i;
            maxVotes = votes[i];
        }
    }
    *confidence = (float)votes[classIdx] / 5;
    return classIdx;
}

