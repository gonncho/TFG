# Resultado automatizado ML-DSA sobre OP-TEE/QEMU

- Log analizado: `/home/goncho/Escritorio/CUARTO/TFG/laboratorio/optee/out/bin/serial0.log`
- Numero de ejecuciones: 20
- Verificacion correcta en todas las ejecuciones: si

| Run | Keygen (us) | Sign (us) | Verify (us) | verify_ok | pk prefix |
| --- | ---: | ---: | ---: | --- | --- |
| 1 | 37575 | 25457 | 3950 | 1 | bec60a875be7c063e6b8b047a8ee82df... |
| 2 | 29107 | 25299 | 3191 | 1 | af2c0aee6fe9d6c8c844aefd26b73a66... |
| 3 | 29134 | 20439 | 3207 | 1 | 496da92503f1c068dbcb5b0fd3d382ba... |
| 4 | 30574 | 20078 | 3141 | 1 | da731c69ab996b8c1639175e3c8d539f... |
| 5 | 29719 | 29125 | 3393 | 1 | 5fc5d79bea78bf1b69705c312e860202... |
| 6 | 28270 | 19918 | 3141 | 1 | 59e14bbd6a4758c71ab22c2102a6a45c... |
| 7 | 28036 | 19383 | 3052 | 1 | f35240724cba56d754f81162676ddf85... |
| 8 | 31761 | 24209 | 3123 | 1 | 74df26a83b7ff7b07d1911bad9751242... |
| 9 | 28191 | 17970 | 3111 | 1 | f7410bade7f6c98ebf1843841690a41e... |
| 10 | 28907 | 21660 | 3139 | 1 | 64fadeda0c89d459597b22069ffc9ab0... |
| 11 | 28557 | 19023 | 3038 | 1 | 2e4c602ab2e5ca0906a16acedb80c430... |
| 12 | 28782 | 19268 | 3378 | 1 | eb574d26abadaa6b9b3c24a706cc6362... |
| 13 | 30229 | 23190 | 3019 | 1 | 68be2a62571763343674ba93bcfb0c9a... |
| 14 | 28254 | 20725 | 3283 | 1 | 93cf0412aa9ac64181e7712d37d2bdc2... |
| 15 | 28457 | 22017 | 3068 | 1 | 0fdbf6adf3b122fdd327d62c3811997e... |
| 16 | 27314 | 22644 | 3200 | 1 | a13775be99ea2f79f8996ca2ba12688f... |
| 17 | 28603 | 20214 | 3343 | 1 | f620ac4fde70d968b32321e6bef0e70b... |
| 18 | 29685 | 24522 | 3104 | 1 | 729dad84e8da03f850c139366052cd14... |
| 19 | 29557 | 21495 | 3524 | 1 | f6bdf601f8cad6ec76a79625cc46283f... |
| 20 | 29492 | 36928 | 3084 | 1 | 3b0b0e4d56a97761e8af9bd8846fc2d7... |

## Medias

- Keygen: 29510 us
- Sign: 22678 us
- Verify: 3224 us

## Resumen estadístico

- Keygen: min 27314 us, max 37575 us, desviacion tipica 2094.33 us
- Sign: min 17970 us, max 36928 us, desviacion tipica 4215.36 us
- Verify: min 3019 us, max 3950 us, desviacion tipica 211.83 us
