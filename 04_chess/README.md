# ESE Reference 04 — Chess search

## Reproduzir
Em Linux, com compiladores C/C++17 e Python 3 (apenas testes/build):

```sh
sh build.sh
python3 test.py
python3 benchmark.py
./chess ab search 4 'rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1'
```

A saída CSV é nodes,score,move,time_ms. Executar na pasta do projeto, que deve ser confiável. Não executar bibliotecas provenientes de terceiros. O benchmark mede o intervalo entre dlopen e dlclose, incluindo cálculo; exclui arranque do processo e impressão. Três amostras, mediana, CPU Xeon Platinum 8573C em ambiente virtualizado Linux; frequência, afinidade e ruído não controlados. Não há medições de energia/RSS. Comparação emparelhada do mesmo código com/sem PRUNE (inclui ordenação de capturas); não prova superioridade de linguagem.

## Decisões
Host C pequeno, contrato C ABI, duas bibliotecas C++17 derivadas do mesmo código para reduzir divergências. O algoritmo de referência mantém todos os ramos; alpha-beta usa limites matemáticos e ordenação de capturas. A raiz usa janela completa para cada jogada, preservando a escolha em empate pela ordem original. A representação de tabuleiro por array de 64 inteiros foi escolhida por auditabilidade, não por superioridade face a bitboards. O host seleciona explicitamente a variante; política automática e residência HOT não implementadas. O módulo é carregado por tarefa; dlclose não garante retirada de RAM. Não há dependência de GPU nem threads criadas pelo programa. Vetores e cópias de posição são oportunidades de otimização ainda não medidas.

## Diagrama
```mermaid
flowchart TD
  CLI --> Host[Host C: validação e despacho]
  Host --> ABI[Contrato C ABI]
  ABI --> Base[libbase.so: minimax]
  ABI --> AB[libab.so: alpha-beta]
  Base --> Result[Resultado e dlclose]
  AB --> Result
  Build[Build e testes Python] -.-> Host
```

## Rastreabilidade normativa
| Artigo | Evidência / lacuna |
|---|---|
| 1 Independência | ABI separa implementação; loader POSIX apenas. |
| 2 Polyglot | C/C++/Python; escolha não validada contra outras linguagens. |
| 3 Decomposição | Host e motor independentes; regras partilhadas. |
| 4 Loading | dlopen/dlsym/dlclose por tarefa. |
| 5 Interfaces | engine.h; versão formal e negociação ainda em falta. |
| 6 Portabilidade | Código C/C++ standard com loader POSIX; outras plataformas não testadas. |
| 7 Eficiência | Benchmark comparativo; não prova ótimo global. |
| 8 Bloat | Sem GPU/serviço permanente; RSS não medido. |
| 9 Hardware | Mesma máquina e um thread. |
| 10 Compreensibilidade | Código curto, comentários, documentação; revisão humana pendente. |
| 11 Energia | Não medida; não inferir joules de tempo. |
| 12 Imutabilidade | Artigos preservados; lacunas declaradas. |
| 13 PGMR | Benchmarks disponíveis; política automática ausente. |
| 14 Storage | Variantes independentes em disco. |
| 15 Segurança | Validação parcial; não qualificado. |
| 16 Falha | Erros de entrada/loader e exceções tratados; falhas de processo não isoladas. |
| 17 Degradação | Não há fallback automático. |
| 18 Recuperação | Sem estado persistente; repetir operação pura, recuperação não testada. |
| 19 Menor confiança | Sem rede; biblioteca in-process tem privilégios do host. |
| 20 Simplicidade segura | Sem protocolo remoto; não é garantia de segurança. |
| 21 Sem obscuridade | Código aberto à inspeção. |
| 22 Auditabilidade | Fonte, fixtures e amostras publicadas no dossier. |
| 23 TCB | Host pequeno, mas loader/libc/libstdc++ e OS integram a confiança. |
| 24 Classes de falhas | Limites de profundidade e parsing parcial; C/C++ não garante memory safety. |
| 25 Evidência | 36 checks e benchmarks; auditoria, fuzzing e análise formal pendentes. |

## Limitações e modelo de ameaças
Protótipo de pesquisa, não motor competitivo nem jogo completo. Não implementa repetição tripla, regra dos 50 lances, material insuficiente, relógio, UCI ou interface gráfica. FEN parcialmente validado, não prova alcançabilidade legal nem valida todos os campos. Sem quiescence, iterative deepening, bitboards, transposition tables ou limite temporal. A profundidade 5 pode ser cara. O módulo não confiável pode executar código arbitrário no host; distribuição autenticada, sandbox, timeout e fallback devem preceder uso de produção. Nenhuma garantia de invulnerabilidade. Perft valida contagens, não todas as posições possíveis. Fixtures conhecidas: posição inicial, Kiwipete e posição 3 de perft (Chess Programming Wiki, Perft Results; valores de referência usados offline). Não há testes de hardware antigo, ARM/RISC-V, energia ou UX. Próximos passos: sanitizers, fuzzing, comparação com motor independente, medição de RSS e joules, loader multiplataforma, isolamento e benchmarks de qualidade de jogo.

## Revisão 1.4
O README raiz contém o guia conceptual e de reprodução atualizado. `QUALIFICATION.md` documenta os novos mecanismos e a matriz de conformidade. `engine_v13.cpp` e `host_v13.c` são referências históricas, não entradas do build. `results_v14.csv` e `tests_v14.txt` são os resultados atuais. `run_safe.sh` limita recursos, não é uma sandbox. Não usar módulos de terceiros. O benchmark não mede energia. A execução automática usa a política compilada em `policy.h`.

## v1.5

Novas variantes `root`, `tactical`, `positional`. Consultar QUALIFICATION_v15.md para decisões, reprodução e limites. `auto` seleciona `root` no perfil medido. `tactical` e `positional` são experimentais e têm objetivo distinto; não entram na política automática.
