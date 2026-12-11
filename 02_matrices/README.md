# ESE Reference 02 — motor matricial
Protótipo experimental, Linux POSIX, GCC/GFortran 14.2, Xeon Platinum 8573C. Não é uma implementação certificada dos 25 artigos.

## Reproduzir
`sh build.sh`; `python3 test.py`; `./host c 1024 3` (referência), `./host l 1024 3` (C contíguo), `./host f 1024 3` (Fortran contíguo). Executar na pasta do projeto, em diretório confiável, sem permissões de escrita para terceiros. Python é apenas ferramenta de desenvolvimento. `python3 profile.py` produz a política experimental a partir de results.csv. A escolha ainda é manual no host. Um pedido corresponde a uma sessão de 1–20 multiplicações; a biblioteca fica carregada durante a sessão e é libertada no fim.

## Arquitetura e contrato
```
Build: C + Fortran -> bibliotecas .so independentes
                 benchmark -> CSV -> política JSON (offline)
Runtime: host -> dlopen de UMA variante -> ese_mul_v1 -> dlclose
            | buffers A,B,C do host | validação independente |
```
O contrato exige n entre 1 e 2048, três buffers distintos de n*n elementos de 32 bits, entradas 0..15, sem retenção de ponteiros e retorno 0 em sucesso. C e Fortran partilham a representação binária na plataforma testada (inteiros não negativos); o máximo de uma célula é 460800. Três matrizes de 1024 ocupam 12 MiB, sem contar runtime, páginas e bibliotecas. Não há GPU, rede, persistência de dados nem serviços. O baseline percorre B por coluna; os outros percorrem B e C contiguamente. O C otimizado permite separar efeitos da linguagem dos efeitos do algoritmo. A biblioteca é carregada explicitamente; dlclose não garante libertação física imediata. Caminhos relativos são aceitáveis apenas para laboratório confiável. Não executar bibliotecas de origem desconhecida.

## Matriz de rastreabilidade — artigos
|Artigo|Evidência ou lacuna|
|---|---|
|1 Independência|Contrato comum; só POSIX validado, backends Windows e outras arquiteturas pendentes.|
|2 Poliglota|C e Fortran; comparação com C otimizado.|
|3 Decomposição|Host, kernels, build e análise separados.|
|4 Carga dinâmica|dlopen/dlsym/dlclose; uma variante por sessão.|
|5 Interfaces|ABI pequena, contrato acima; versionamento apenas pelo símbolo v1.|
|6 Portabilidade binária|Build separado; cross-build e testes noutras plataformas pendentes.|
|7 Eficiência|Medições de latência; energia e RSS pendentes.|
|8 Anti-bloat|Sem runtime Python na execução, sem GPU ou serviços; inventário transitivo pendente.|
|9 Hardware|Mesmo hardware, algoritmo primeiro.|
|10 Compreensibilidade|Poucos ficheiros e responsabilidades claras.|
|11 Energia|Não medida; não se deduz energia a partir de latência.|
|12 Imutabilidade|Nenhuma exceção aprovada; lacunas explícitas.|
|13 Residência|Sessão mantém kernel; política offline estimada; não integrada nem baseada em frequência real.|
|14 Storage|Três variantes distribuíveis, apenas uma carregada.|
|15 Segurança|Validação de dimensão/entradas; não qualificado.|
|16 Assume failure|Erros de carga e alocação sinalizados; injeção sistemática pendente.|
|17 Degradação|Fallback automático e isolamento pendentes.|
|18 Recuperação|Tarefa pura repetível; não existe checkpoint nem teste de recuperação.|
|19 Menor confiança|Nenhuma rede; sem sandbox ou redução explícita de privilégios.|
|20 Simplicidade segura|ABI reduzida; auditoria pendente.|
|21 Sem obscurantismo|Código e contrato públicos ao leitor; segurança não demonstrada.|
|22 Auditabilidade|Fontes e resultados fornecidos.|
|23 TCB mínimo|Host e kernel no mesmo processo; sem análise formal do TCB.|
|24 Classes de vulnerabilidades|Limites e aritmética exata; C/Fortran não garantem memory safety.|
|25 Evidência|CSV e 7 testes; falta fuzzing, threat model completo, assinatura e ensaios destrutivos.|

## Validação e limites
64 células determinísticas por execução e checksum integral (não criptográfico); igualdade de checksum não prova igualdade matemática de todas as células. O primeiro kernel Fortran falhou na validação devido a índice de base 1; corrigido antes da recolha final. Os 7 testes adicionais passaram. Tempos medem apenas chamada do kernel; load_seconds mede carga e resolução do símbolo, não unload. Três repetições, sem afinidade CPU, sem controlo térmico ou carga concorrente, C otimizado medido posteriormente. Não inferir superioridade geral de linguagem. Para qualificação: comparação alternada com afinidade e mais repetições, medição de energia por tarefa incluindo carga e validação, RSS/peak, latência p95/p99, validação integral contra oráculo, sanitizers, fuzzing, processo isolado, assinatura e carregamento seguro, fallback e recuperação, matriz de CPUs/OS e teste de UX. Não há qualquer alegação de conformidade integral.
