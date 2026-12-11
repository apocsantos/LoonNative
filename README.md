# SDLLABS — Extreme Simplicity Engineering (ESE)

**Dossier v1.4 · Constituição de 25 artigos · Português de Portugal**

> Fazer mais com muito menos. Segurança e resiliência desde a conceção. Nunca compensar uma deficiência de software com hardware sem antes investigar a deficiência.

## O que estamos a propor?

ESE é uma doutrina de engenharia transversal a todos os projetos SDLLABS, e não uma linguagem, framework ou produto. LoonNative poderá materializá-la numa plataforma reutilizável. LoonOS, LoonCash, LoonCash AI, Vault, LoonInfra e os restantes projetos deverão aplicar as mesmas regras. A base filosófica é *The Art of Unix Programming* (Eric S. Raymond, 2003) e a discussão de *What Modern Software Forgot About Unix*.

A proposta é construir software que execute a mesma tarefa corretamente, com menos energia, menos RAM, menos capacidade de CPU/GPU e melhor resposta. O objetivo não é obter o menor executável: é obter a melhor experiência possível com o mínimo de hardware. Uma distribuição maior é aceitável se diminuir o custo real de execução. Segurança, integridade e recuperação são requisitos superiores, não métricas que se possam trocar por velocidade.

## Como funciona na prática?

```mermaid
flowchart TD
  A[Problema e modelo de ameaças] --> B[Componentes pequenos e contratos estáveis]
  B --> C[Implementações alternativas em linguagens adequadas]
  C --> D[Build: testes, profiling e benchmarks]
  D --> E[Política de seleção e residência]
  E --> F[Host nativo mínimo]
  F --> G[Módulos HOT residentes]
  F --> H[Módulos COLD carregados a pedido]
  H --> I[Executar, libertar, descarregar]
  F --> J[Processo isolado para fronteiras de confiança]
  J --> K[Conter, recuperar e verificar]
```

A aplicação depende de um contrato, não de uma linguagem. Por exemplo, uma operação escrita em C pode ser substituída por Fortran ou Rust se medições equivalentes demonstrarem vantagem. DLL no Windows, SO no Linux e dylib no macOS são mecanismos possíveis. O contrato deve especificar tipos, versões, ownership, erros e ciclo de vida. Uma biblioteca dinâmica não é uma sandbox.

O build identifica as operações frequentes através de workloads reais e gera políticas: HOT permanece disponível, WARM fica residente enquanto justificado, COLD é carregado apenas para a tarefa, UNUSED não é carregado. A residência lógica não garante RAM física; não se deve fixar páginas indiscriminadamente. O sistema operativo e a pressão de memória continuam relevantes. A política não é um runtime pesado. Os protótipos apenas implementam parte desta visão.

## Constituição: o que é obrigatório?

| Artigo | Regra resumida |
|---|---|
| 1 | Independência tecnológica: substituir implementações sem reconstruir o sistema. |
| 2 | Polyglot: escolher a linguagem pela tarefa e por evidência. |
| 3 | Decompor complexidade em executáveis, bibliotecas ou módulos autónomos. |
| 4 | Carregar a pedido, executar, libertar e descarregar com segurança. |
| 5 | Contratos mínimos, claros, estáveis e interoperáveis. |
| 6 | Portabilidade de fonte e variantes nativas; fallback onde necessário. |
| 7 | Eficiência acima de fidelidade a uma tecnologia. |
| 8 | Zero bloat desnecessário em execução. |
| 9 | Investigar ineficiência antes de aumentar hardware. |
| 10 | Um único engenheiro deve conseguir compreender a arquitetura integral. |
| 11 | Medir e minimizar energia por trabalho útil e em repouso. |
| 12 | Nenhum agente altera regras unilateralmente; exceções explícitas para aprovação. |
| 13 | Residência orientada por perfis reais de utilização. |
| 14 | Storage flexível; eficiência de execução acima de tamanho em disco. |
| 15 | Segurança, integridade, correção e resiliência acima de otimizações. |
| 16 | Assumir falhas e comprometimentos possíveis. |
| 17 | Degradação controlada, preservando operações seguras. |
| 18 | Recuperação verificável e testada. |
| 19 | Confiança e privilégios mínimos. |
| 20 | Segurança através de simplicidade, sem remover defesas necessárias. |
| 21 | Nunca depender de obscuridade. |
| 22 | Arquitetura e mecanismos auditáveis; segredos legítimos protegidos. |
| 23 | Minimizar a base de código e componentes de confiança. |
| 24 | Eliminar classes de vulnerabilidades por conceção. |
| 25 | Garantias sustentadas por evidência e modelo de ameaças. |

Estas sínteses não substituem a redação integral no whitepaper v1.3, preservado. A regra 13 complementa a 4: módulos frequentes podem permanecer residentes. O código de referência é demonstrativo e não constitui certificação.

## Quatro exemplos: por que existem?

| Pasta | Problema | O que demonstra |
|---|---|---|
| `01_reference/` | Análise numérica | ABI C/C++, residência seletiva e persistência transacional. |
| `02_matrices/` | Multiplicação matricial | Localidade de memória: ganho histórico de 18,71× face ao baseline. |
| `03_tetris/` | Pesquisa combinatória | Cache pode ajudar a profundidade 5 (1,53× histórico), mas penalizar cargas pequenas. |
| `04_chess/` | Pesquisa de jogadas legais | Alpha-beta, variantes independentes, cache limitada, máscara de ocupação, iterative deepening e seleção gerada por benchmark. |

Cada exemplo contém fonte, documentação, testes e dados históricos. A v1.4 modifica apenas o xadrez e a documentação; os PDFs e os outros programas são preservados. Os testes anteriores não foram repetidos nesta revisão.

## Começar pelo xadrez

Linux, GCC/G++ com C++17, Python 3 para testes/build, shell POSIX. Nenhuma GPU ou Python é necessária na execução do binário. Executar numa pasta confiável, sem módulos de terceiros.

```sh
cd 04_chess
sh build.sh
python3 test.py
python3 test_extended.py
python3 qualify.py
sh build.sh                    # incorpora a política gerada
FEN='rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1'
./chess auto search 4 "$FEN"
sh run_safe.sh auto iter 8 "$FEN" 100
```

A saída CSV contém nós, pontuação em centipeões, jogada e milissegundos. `iter` escreve a última profundidade completa em stderr. A variante automática é selecionada no build pelo tempo agregado normalizado em quatro workloads; não é uma otimização energética demonstrada nem PGMR completo. O supervisor limita memória virtual, CPU e tempo, mas não impede acesso a ficheiros ou rede. Não executar código não confiável.

## Resultados novos (v1.4)

Posição inicial, profundidade 4, mediana de 3 execuções: minimax 332,369 ms; alpha-beta 20,607 ms (~16,13×); tabela de transposições 23,551 ms; máscara de ocupação 21,121 ms. A variante alpha-beta foi selecionada no agregado. A tabela reduz alguns nós no final de partida, mas o custo de hash, inicialização e memória não compensou neste perfil. Não há razão para impor a cache. Máscara auxiliar não é um motor bitboard completo. O teste usa a mesma avaliação material e posição; não demonstra nível Elo.

76 verificações funcionais e de integração (36 originais, 38 adicionais, 2 de despacho/supervisão); 74 repetidas com GCC UndefinedBehaviorSanitizer. O primeiro ensaio UBSan com Clang não carregou a biblioteca; não é contabilizado. Os valores de tempo incluem carregamento e descarregamento, mas não arranque do processo. O ambiente não disponibiliza RAPL/powercap, pelo que energia não foi medida. Hardware antigo, ARM/RISC-V e Windows não foram testados.

## Como saber se uma implementação cumpre ESE?

1. Definir invariantes funcionais, ameaças, estado recuperável e experiência esperada.
2. Medir baseline e variantes com entradas idênticas, workloads representativos e hardware declarado.
3. Comparar latência (incluindo cauda), throughput, pico de RSS, energia por tarefa, atividade em repouso e requisitos mínimos; não deduzir joules a partir de tempo.
4. Rejeitar regressões de segurança ou correção, ainda que sejam rápidas. Testar falhas, entradas hostis, recuperação e limites de recursos.
5. Documentar decisão, evidência, alternativas rejeitadas e limitações. Repetir em hardware modesto e arquiteturas distintas.
6. Só declarar conformidade depois de evidência por artigo. Não flexibilizar a Constituição para aprovar um protótipo.

## Estado e próximos passos

Consultar `04_chess/QUALIFICATION.md` para a matriz de 15 marcos e o estado dos 25 artigos no motor. O motor ainda não é um jogo completo, não possui GUI nem UCI, não implementa todas as regras de empate, não dispõe de sandbox ou autenticação de módulos, nem tem medições de energia. A v1.4 não encerra artificialmente os marcos pendentes. Não é um produto para produção.

## Documentos

- `Whitepaper_ESE_v1.3.pdf`: documento de 36 páginas, com a Constituição e quatro exemplos até à revisão anterior.
- `Whitepaper_ESE_v1.2.pdf` e `01_Whitepaper_original.pdf`: histórico preservado.
- `04_chess/QUALIFICATION.md`: suplemento v1.4, decisões, evidência e limitações.
- `04_chess/results_v14.csv` e `tests_v14.txt`: resultados da revisão.

Referências filosóficas: [The Art of Unix Programming](https://www.catb.org/~esr/writings/taoup/html/), [What Modern Software Forgot About Unix](https://youtu.be/io7OMYdS-Ps). Não foi feita uma nova análise integral do vídeo nesta revisão.

## Atualização v1.5 — xadrez: menos trabalho, não mais hardware

O dossier contém sete variantes do motor de xadrez. Cinco calculam o mesmo objetivo material; duas experimentam pesquisa tática e avaliação posicional. A seleção automática escolhe `root` pela latência medida entre variantes equivalentes. Na posição inicial a quatro meios-lances, a pesquisa passou de 206604 para 1441 nós (373,72 para 3,71 ms), com RSS mediano igual de 1664 KiB. Não há demonstração de força competitiva nem de poupança energética. Consultar [qualificação v1.5](04_chess/QUALIFICATION_v15.md), [resultados](04_chess/results_v15.csv) e [testes](04_chess/tests_v15.txt). O PDF v1.3 é preservado como documento histórico; as revisões posteriores encontram-se em Markdown. A Constituição de 25 artigos permanece inalterada.

Para reproduzir: entrar em `04_chess`, executar `sh build.sh`, `python3 test.py`, `python3 test_extended.py`, `python3 test_v15.py`, `python3 bench_v15.py` e novamente `sh build.sh` para incorporar a política gerada. Linux, compiladores C/C++17, Python 3 e GNU time são necessários para os testes/build; Python não é requisito de execução do motor.

## Atualização v1.6
A secção histórica acima mantém-se para rastreabilidade. A revisão atual tem oito variantes de xadrez, 144 verificações aprovadas e seleção automática de bitboard híbrido. Ver `04_chess/QUALIFICATION_v16.md`, `results_v16.csv` e `tests_v16.txt`. A qualificação CHESS-15 permanece aberta. O PDF consolidado reorganiza a Constituição, diagramas, documentação e código em duas colunas A4; a fonte executável permanece no pacote incorporado. Os resultados de outras revisões e projetos são históricos.
