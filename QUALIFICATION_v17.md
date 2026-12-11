# CHESS-15 — Relatório de qualificação ESE v1.7

11 de dezembro de 2026 | Resultado do gate: **NÃO APROVADO para conformidade integral**. Avaliação dos 25 artigos executada. Nenhuma regra eliminada ou flexibilizada. Esta é uma implementação de referência experimental, não uma certificação nem um motor competitivo qualificado.

## Resumo executivo

Linux x86_64, AMD EPYC 9V74, um thread de computação. O build nativo e o CMake Release foram executados. Existem 11 bibliotecas de motores independentes, das quais nove partilham a avaliação material exata; as variantes tática e posicional mudam o objetivo e não concorrem na comparação equivalente. O novo motor `pure` guarda o tabuleiro em bitboards por peça e máscaras de ocupação, sem matriz auxiliar. A geração de deslizamentos ainda percorre raios; não há magic bitboards. Fortran e AVX2 são candidatos independentes, não requisitos.

A posição inicial a quatro meios-lances obteve 319.285 ms (minimax) e 3.129 ms (pure), medianas de cinco execuções. Aceleração 102.03×; redução de tempo 99.02%; 206604 para 1441 nós; RSS mediano 1664 KiB para ambos. O resultado e a jogada b1c3 mantiveram-se. Comparação no mesmo equipamento e objetivo, não com motores competitivos. Os números de uma execução anterior desta revisão diferiram por variabilidade; o CSV final foi recolhido após refatorar o loader. Não comparar tempos absolutos entre CPUs de revisões diferentes.

O build seleciona pure a partir de três cargas, por latência normalizada sob um teto de RSS medido de 8192 KiB. O teto é um parâmetro experimental e não um mínimo de hardware nem garantia de memória futura. A decisão pode mudar noutro equipamento. A frequência de utilização foi perfilada em 1200 pesquisas sintéticas: 100 pedidos curtos por sessão tiveram medianas de 6,399 ms em modo COLD e 3,268 ms em HOT; 20 pesquisas mais longas tiveram 116,116 e 114,784 ms. O módulo fica logicamente residente no cliente interativo, não se fixa RAM física. O comando isolado descarrega após utilização.

## Resultados dos testes

1414 verificações aprovadas, reunidas em `tests_v17.txt`, incluindo sobreposição entre suites, fixtures e candidatos. O ensaio inicial agregado foi interrompido; as suites em falta foram executadas separadamente. A primeira fixture de limite de saída usava Python e não funcionava sob o limite de memória; foi substituída por um executável C que passou os testes. O erro de sintaxe inicial na conversão da representação foi corrigido antes da compilação final. Oito testes de autenticação incluem adulteração de host, módulo, manifesto e assinatura, chave incorreta e rejeição de symlink/FIFO. O filtro seccomp passou seis probes de negação e 12 equivalências de pesquisa. A interface X11 passou três interações reais via Xvfb (jogada ilegal, jogada legal com resposta, reset).

309 verificações foram repetidas com GCC UndefinedBehaviorSanitizer em root, bitboard e pure: 26 regressões, 250 mutações, seis transições e 27 perft adicionais. Não são 309 casos novos, não cobrem todos os módulos e não substituem ASan, fuzzing guiado por cobertura ou auditoria independente. O kernel C escalar compilou para AArch64 e RISC-V; são objetos ELF, não execuções do programa completo. `cmake_validation_v17.txt` regista o smoke test do build CMake em Linux.

## Marcos CHESS-01 a CHESS-15

| Marco | Estado | Evidência / gate pendente |
|---|---|---|
| CHESS-01 | Testado localmente | Minimax/alpha-beta, equivalência e perft. |
| CHESS-02 | Testado localmente | `pure` sem matriz de 64 casas; ataques por máscaras e raios; não exige magic bitboards. |
| CHESS-03 | Testado localmente | TT de dimensão limitada; equivalência; não selecionada no perfil por latência. |
| CHESS-04 | Testado localmente | Iterative deepening, publicação de última profundidade completa; deadline cooperativo, não hard real-time. |
| CHESS-05 | Parcial | Quiescence limitada, testes táticos; qualidade não calibrada. |
| CHESS-06 | Parcial | Avaliação posicional inicial, não há resultados de força competitiva. |
| CHESS-07 | Testado localmente | Fortran bind(C), C SIMD/escalar e C++; comparação funcional e de latência. |
| CHESS-08 | Testado no perfil local | Política gerada, despacho auto, HOT/COLD; sem energia e perfis reais. |
| CHESS-09 | Parcial | AVX2 opcional, fallback escalar, objetos ARM/RISC-V; loader Windows fonte-only; execução multiarquitetura pendente. |
| CHESS-10 | Parcial | Orçamento TT explícito (0 desativa); RSS medido; adaptação global sob pressão pendente. |
| CHESS-11 | Parcial | Assinatura, filtro pós-load, limites, recuperação de desenvolvimento; faltam isolamento pré-load e clientes autenticados, persistência. |
| CHESS-12 | Bloqueado | Contador energético indisponível; ferramenta e protocolo entregues, não há joules medidos. |
| CHESS-13 | Protótipo funcional | GUI X11 com interação testada, sessão e regras de empate; UX/acessibilidade/latência em hardware real pendentes. |
| CHESS-14 | Bloqueado/parcial | UCI síncrono e comparador testado contra o próprio motor; Stockfish não instalado, sem Elo ou partidas comparativas. |
| CHESS-15 | Avaliado; NÃO APROVADO | Matriz completa abaixo. Gate permanece aberto por falta de evidência integral. |

## Matriz de rastreabilidade — 25 artigos

D = princípio demonstrado dentro do âmbito local explícito (não certificação universal). P = parcial. B = bloqueado por falta de medição ou ambiente. Todos os requisitos constitucionais continuam em vigor.

### Artigo 1 — Independência tecnológica [P]

**Evidência:** module_loader.c, ABI, 11 variantes; CMake e backends Windows/POSIX.

**Lacuna:** Windows/macOS e substituição em outras arquiteturas não executados.

### Artigo 2 — Polyglot Native Engineering [P]

**Evidência:** C, C++ e Fortran; comparação do mesmo objetivo; Python fora do núcleo.

**Lacuna:** Não se demonstrou superioridade universal de uma linguagem nem energia por variante.

### Artigo 3 — Decomposição da complexidade [D]

**Evidência:** Host, motores, kernels, sessão, UI/UCI, sandbox e ferramentas separados.

**Lacuna:** Demonstrado para este protótipo; manter auditorias à medida que cresce.

### Artigo 4 — Carregamento dinâmico seletivo [D]

**Evidência:** Host one-shot abre, pesquisa e descarrega; sessão mantém só variante selecionada.

**Lacuna:** dlclose lógico não garante libertação física imediata; teste de unload não é prova universal.

### Artigo 5 — Contratos universais [P]

**Evidência:** engine.h, game_session.h, module_loader.h; C ABI, buffers do chamador e versão 2.

**Lacuna:** ABI testada apenas no ambiente local; símbolos opcionais e versionamento devem amadurecer.

### Artigo 6 — Portabilidade binária/arquitetural [P]

**Evidência:** Core loader POSIX/Windows; fallback escalar; objetos AArch64/RISC-V compilados.

**Lacuna:** Não existe execução integral validada em ARM, RISC-V, Windows, macOS ou hardware antigo.

### Artigo 7 — Eficiência acima da fidelidade [P]

**Evidência:** Nove candidatos equivalentes, cinco repetições, seleção pure por latência sob limite RSS.

**Lacuna:** Energia, mais cargas e força de jogo ainda por medir.

### Artigo 8 — Zero bloat em execução [P]

**Evidência:** Sem GPU obrigatória, thread único, TT opcional, módulos frios não carregados.

**Lacuna:** Atividade em repouso, footprint total e energia ainda não qualificados.

### Artigo 9 — Hardware como último recurso [D]

**Evidência:** Mesma máquina, mesmo resultado, 206604 para 1441 nós.

**Lacuna:** Demonstração de redução de trabalho, não requisito mínimo de CPU certificado.

### Artigo 10 — Compreensão por um humano [P]

**Evidência:** Fontes, contratos, decisões e diagramas documentados; separação de políticas.

**Lacuna:** Falta revisão independente de compreensibilidade e complexidade.

### Artigo 11 — Eficiência energética extrema [B]

**Evidência:** energy.py e protocolo de medição; ambiente sem powercap/RAPL.

**Lacuna:** Joules/tarefa e consumo em repouso reais obrigatórios; não inferidos a partir do tempo.

### Artigo 12 — Imutabilidade normativa [D]

**Evidência:** Os 25 artigos mantidos; lacunas explicitadas em vez de alterar critérios.

**Lacuna:** Ratificação e governação organizacional continuam a depender do responsável.

### Artigo 13 — Residência orientada por perfis [P]

**Evidência:** 1200 pesquisas sintéticas; HOT/COLD medidos; seleção incorporada no build.

**Lacuna:** Faltam perfis de utilizadores representativos, pressão de memória e energia.

### Artigo 14 — Eficiência runtime acima de storage [D]

**Evidência:** Distribuição pode conter 11 motores; só o escolhido é carregado para pesquisar.

**Lacuna:** Tamanho em disco não é o critério de seleção; medir I/O quando relevante.

### Artigo 15 — Segurança acima de tudo [P]

**Evidência:** Modo autenticado, seccomp fail-closed, validação, testes e ameaças documentadas.

**Lacuna:** Inicializadores antes do filtro; UI/UCI ainda não usam caminho seguro.

### Artigo 16 — Assumir falhas [P]

**Evidência:** Mutações, adulteração, ausência de biblioteca, timeout e falha dupla.

**Lacuna:** Incidentes físicos e cadeia comprometida não exercitados integralmente.

### Artigo 17 — Degradação controlada [P]

**Evidência:** Fallback root no supervisor de desenvolvimento apenas para objetivo equivalente.

**Lacuna:** Falta fallback autenticado, recuperação de sessão e política de degradação geral.

### Artigo 18 — Recuperação verificável [P]

**Evidência:** Testes de recuperação de pedidos e rollback de posição UCI inválida.

**Lacuna:** Partida volátil; persistência/recuperação após crash e desastre não implementadas.

### Artigo 19 — Confiança e privilégio mínimos [P]

**Evidência:** Seccomp permite apenas chamadas necessárias após load, saída limitada e no_new_privs.

**Lacuna:** Isolamento pré-load, mesma UID e autenticação integral dos clientes não qualificados.

### Artigo 20 — Segurança pela simplicidade [P]

**Evidência:** Pequeno contrato, fronteira de processo, separação de política, sem rede obrigatória.

**Lacuna:** Revisão independente de complexidade e minimização das defesas ainda necessária.

### Artigo 21 — Sem segurança pelo obscurantismo [D]

**Evidência:** Código e modelo públicos, chaves fora do software, algoritmos reconhecidos.

**Lacuna:** Não é uma prova de segurança absoluta; proteção de segredos legítimos preservada.

### Artigo 22 — Projeto aberto e auditável [P]

**Evidência:** Fontes integrais, contratos, modelo de ameaças, evidência e código no PDF/ZIP.

**Lacuna:** Falta auditoria independente, proveniência e reprodução bit a bit.

### Artigo 23 — TCB mínima [P]

**Evidência:** Separação de host, sessão e motores, filtro pequeno; sem runtime Python no motor.

**Lacuna:** TCB do SO, loader, toolchain e OpenSSL ainda não inventariada/quantificada integralmente.

### Artigo 24 — Eliminar classes de vulnerabilidades [P]

**Evidência:** Assinatura elimina aceitação de adulterações testadas; filtro reduz chamadas; limites e validação.

**Lacuna:** C/C++ permanece com risco de memory safety; falta ASan/fuzzing de cobertura e isolamento pré-load.

### Artigo 25 — Segurança baseada em evidência [P]

**Evidência:** 1414 verificações locais e 309 repetições UBSan; modelo de ameaças e limites explícitos.

**Lacuna:** Não há auditoria independente nem evidência completa para o gate de produção.

## Critérios de fecho externos (obrigatórios, não promessas)

- Segurança: executar auditoria independente; isolamento antes de carregar código, autenticar os clientes, testar chaves/revogação/antirollback, builds reproduzíveis, SBOM, ASan e fuzzing de cobertura; testar recuperação segura de partidas e atualizações. O modelo de ameaças está em THREAT_MODEL_v17.md.
- Portabilidade: compilar e executar suites em Windows x86_64, Linux ARM64, RISC-V e pelo menos um computador de recursos modestos. Declarar versões de SO, CPU, RAM e toolchain, incluindo falhas e opções desativadas. Testar ausência de GPU e AVX2. Objetos cross-compiled não bastam.
- Energia: medir joules por pedido útil e energia de repouso no mesmo equipamento, com workloads equivalentes, repetição, temperatura e frequência controladas. Usar powercap quando disponível ou medidor externo de energia do sistema completo. Registar escopo do sensor, ruído, duração, energia total e idle; não converter diretamente milissegundos em joules.
- UX: teste humano de jogo e acessibilidade, promoção/empates, latência p95/p99, arranque e cancelamento. O GUI usa letras e pesquisa síncrona curta; não é uma interface de produção.
- Competitividade: motor externo verificado, protocolo UCI, partidas em condições idênticas de tempo, RAM, threads e conjunto de aberturas, com intervalos de confiança. Profundidade e nós de diferentes motores não equivalem a força; não atribuir Elo sem ensaio.
- Governação: responsável ratifica a evidência; nenhuma exceção tácita. Se algum gate falhar, regressar à causa de engenharia em vez de aumentar hardware.

## Referências

FIDE, Laws of Chess (edição efetiva desde 1 janeiro 2023), artigos 9.2, 9.3 e 9.6: https://handbook.fide.com/chapter/e012023. As regras de sessão contemplam repetições, 50/75 movimentos, mate/afogamento e casos usuais de material insuficiente; não todas as posições mortas possíveis nem regras de relógio/torneio. A pesquisa material não incorpora todo o histórico de empates nos ramos futuros.

Chess Programming Wiki, Perft Results: https://www.chessprogramming.org/Perft_Results. Cross-check das fixtures: https://github.com/Timmoth/grandchesstree/blob/main/Perft-Checker/data/perft-canonical-deep.epd.

Stockfish Docs, Developers: https://official-stockfish.github.io/docs/stockfish-wiki/Developers.html. O comparador usa comandos UCI e não inclui código ou binário Stockfish.

A Constituição original, diagramas e exemplos anteriores são preservados no whitepaper consolidado. Nenhuma alegação de energia, invulnerabilidade, portabilidade universal ou superioridade sobre motores modernos é feita.
