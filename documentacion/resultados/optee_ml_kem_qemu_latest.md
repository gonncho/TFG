# Resultado automatizado ML-KEM sobre OP-TEE/QEMU

- Log analizado: `/home/goncho/Escritorio/CUARTO/TFG/laboratorio/optee/out/bin/serial0.log`
- Numero de ejecuciones: 20
- Secreto compartido correcto en todas las ejecuciones: si

| Run | Keygen (us) | Encaps (us) | Decaps (us) | shared_secret_ok | ct prefix |
| --- | ---: | ---: | ---: | --- | --- |
| 1 | 34412 | 3257 | 18446 | 1 | c7cdb1c1129f79938e50644b50b205d9... |
| 2 | 29905 | 2653 | 18265 | 1 | e26517e8d94e4b4a6e20268933e14ffb... |
| 3 | 28945 | 2701 | 18734 | 1 | a383986fb49e0a58be4982af8d4e9c09... |
| 4 | 30488 | 3595 | 17145 | 1 | 9456c02736742594ded815a4180c84f6... |
| 5 | 29716 | 2496 | 16123 | 1 | 6839625b2396e72975ecdde2f77481ec... |
| 6 | 31132 | 2632 | 16197 | 1 | b8476ff3319d46fea3169d7a8c286bc7... |
| 7 | 31604 | 2594 | 18171 | 1 | e4195a273afd932c23c2443f7dd9563a... |
| 8 | 31120 | 2858 | 17470 | 1 | 073ae17a51fd94daa0c6fe3f08db896d... |
| 9 | 28358 | 3593 | 16756 | 1 | ed7ef4ad466dc90ddf087b6db5851567... |
| 10 | 29061 | 2669 | 18666 | 1 | a2160ff2ae8e1b1e1dadad25511b9577... |
| 11 | 29589 | 2556 | 21103 | 1 | d4195d22cfd5f92a1a21a27b2c260aae... |
| 12 | 30441 | 2587 | 16303 | 1 | 778b797a8a78707acbb63b49bc1bdda8... |
| 13 | 27094 | 3533 | 16972 | 1 | 1f585782e55c34e26de9cb96c4fd6d30... |
| 14 | 27767 | 2703 | 16638 | 1 | 19b5e9c3e8dd2b3e22b7a0bff5323405... |
| 15 | 27077 | 2628 | 16897 | 1 | 6f2b32307f09a38f616ba915cd9234d5... |
| 16 | 30918 | 3241 | 17404 | 1 | 2a184a0c3e4a5dd3cebb3727b58fef53... |
| 17 | 29917 | 3662 | 19066 | 1 | 9bfa906904ac49a5cc1282eb449b9e58... |
| 18 | 30857 | 3144 | 17192 | 1 | 61f6541f5154c19d9d4a7171817f9511... |
| 19 | 30458 | 2527 | 17053 | 1 | cd2e704f9e633f7920041455a6027aca... |
| 20 | 31139 | 2643 | 16853 | 1 | cb70d695fbc5ba973ed943f11e043d45... |

## Medias

- Keygen: 29999 us
- Encaps: 2913 us
- Decaps: 17572 us

## Resumen estadístico

- Keygen: min 27077 us, max 34412 us, desviacion tipica 1658.65 us
- Encaps: min 2496 us, max 3662 us, desviacion tipica 403.91 us
- Decaps: min 16123 us, max 21103 us, desviacion tipica 1182.29 us
