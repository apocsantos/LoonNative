# SDLLABS — Extreme Simplicity Engineering (ESE)

**Dossier v1.7 · Constituição de 25 artigos · CHESS-15 avaliado, não aprovado integralmente**

> Do more with much less. Security by Design. Resilience by Design.

## O que propomos?
ESE é uma doutrina universal de engenharia, não uma linguagem, framework ou produto. Aplica-se a todos os projetos SDLLABS. Inspirada na filosofia UNIX e no livro *The Art of Unix Programming*, privilegia componentes simples, autonomia, transparência, portabilidade, eficiência extrema e independência tecnológica. Segurança e resiliência são prioritárias. O objetivo é melhor desempenho e experiência, com o mínimo de hardware e energia; o tamanho em armazenamento não é uma meta isolada.

A aplicação depende de contratos, não da linguagem interna. O build mede implementações equivalentes, seleciona a mais adequada e gera uma política de residência. Módulos frequentes podem permanecer logicamente carregados; os outros são carregados apenas a pedido. Não se exige uma GPU, CPU, tecnologia ou linguagem específica. Não se sacrifica segurança para acelerar benchmarks. Nenhum agente pode modificar a Constituição unilateralmente.

## Como funciona?
```mermaid
flowchart TD
  A[Modelo de ameaças e tarefa] --> B[Contratos mínimos e módulos independentes]
  B --> C[Candidatos nativos e multilinguagem]
  C --> D[Build: testes e benchmarks]
  D --> E[Política de seleção e residência]
  E --> F[Host nativo]
  F --> G[HOT: módulo da sessão]
  F --> H[COLD: carregar, executar, descarregar]
  F --> I[Worker autenticado e filtrado]
  I --> J[Resultado limitado e validado]
```

A residência lógica não garante RAM física. O modo autenticado verifica assinatura e hashes antes de executar; seccomp protege a fase de pesquisa, mas não inicializadores de bibliotecas anteriores ao filtro. Os clientes interativos são experimentais e locais.

## Quatro demonstradores
| Pasta | Demonstração |
|---|---|
| `01_reference/` | Análise numérica, interoperabilidade, persistência e recuperação. |
| `02_matrices/` | Localidade de memória e C/Fortran, ganho histórico de 18,71×. |
| `03_tetris/` | Pesquisa combinatória, cache opcional, ganho histórico de 1,53×. |
| `04_chess/` | Pesquisa de xadrez, 11 variantes, seleção e segurança experimental. |

## Motor de xadrez v1.7
Na posição inicial a quatro meios-lances, a mediana de cinco execuções passou de 319,285 ms para 3,129 ms (102,03×), 206604 para 1441 nós, pico RSS mediano 1664 KiB em ambos. Mesmo objetivo, pontuação e jogada; não é comparação com Stockfish. O motor `pure` guarda o tabuleiro apenas em bitboards e ocupação; Fortran e AVX2 são candidatos alternativos. O build escolheu `pure` pelo perfil local. 1200 pesquisas sintéticas avaliaram HOT/COLD. Sem GPU obrigatória, um thread de computação.

O GUI X11 utiliza uma sessão nativa, cliques, promoção e reset. O UCI é síncrono e limitado. `game_session.c` separa histórico, reivindicação e empates automáticos do algoritmo de pesquisa. O motor de pesquisa ainda não contempla todo o histórico de empates em ramos futuros. O modo autenticado usa chave confiável externa e assinatura Ed25519; o filtro de pesquisa é Linux. Não há certificação de produção.

## Reproduzir em Linux
```sh
cd 04_chess
sh build.sh
sh qualify_v17.sh
python3 bench_v17.py --max-rss-kib 8192
sh build.sh
python3 profile_residency.py
FEN='rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1'
./chess auto search 4 "$FEN"
./chess tt budget 3 "$FEN" 128
./chess_gui
printf 'uci\nisready\nposition startpos\ngo depth 3\nquit\n' | ./chess_uci
```
O build Linux usa C/C++17, GNU Fortran opcional e X11 opcional. A suite completa local usa também Python 3, OpenSSL, Xvfb, xwininfo, libXtst, Clang e readelf. GNU time é necessário para benchmark RSS. Python não é requisito do motor nativo; é usado por ferramentas de build, teste e pelo launcher autenticado opcional. O CMake oferece alternativa de build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build`. Executar a partir do diretório de saída. Windows/macOS e execução ARM/RISC-V não foram validados.

### Autenticação de uma release de teste
Criar a chave privada fora da distribuição e obter a pública por canal independente. Os comandos abaixo destinam-se a um laboratório, nunca a distribuir uma chave privada:
```sh
openssl genpkey -algorithm ED25519 -out /local/privado/key.pem
openssl pkey -in /local/privado/key.pem -pubout -out /local/confiavel/pub.pem
python3 sign_release.py . /local/privado/key.pem
python3 authenticated.py . /local/confiavel/pub.pem pure 4 "$FEN"
```
O ZIP não contém chaves privadas nem binários pré-compilados. O modo autenticado não é uma sandbox de inicializadores; não confiar em código assinado por uma chave desconhecida.

## Evidência e CHESS-15
1414 verificações locais aprovadas (com sobreposição); 309 repetições UBSan de um subset. A matriz dos 25 artigos contém 6 demonstrações locais, 18 estados parciais e 1 bloqueio de medição. O gate integral permanece aberto. Consultar:
- `04_chess/QUALIFICATION_v17.md` — matriz dos 25 artigos e 15 marcos;
- `04_chess/THREAT_MODEL_v17.md` — fronteiras de confiança e riscos residuais;
- `04_chess/results_v17.csv`, `selection_v17.json`, `residency_v17.csv` — medições e decisões;
- `04_chess/tests_v17.txt`, `ubsan_v17.txt`, `cmake_validation_v17.txt` — evidência executada.

Faltam energia real, auditoria independente, isolamento pré-load e clientes autenticados, recuperação persistente, validação em diferentes arquiteturas/hardware modesto, UX de produção e força competitiva. O Stockfish e os contadores energéticos estavam indisponíveis. O comparador UCI e a ferramenta de energia foram entregues, não resultados inexistentes.

O whitepaper consolidado acompanha este ZIP separadamente e incorpora uma cópia do ZIP. Inclui os 25 artigos, todos os diagramas e exemplos históricos e a revisão atual em duas colunas. `README_v16.md` conserva a descrição histórica; a versão atual prevalece quanto ao estado técnico. A licença de distribuição definitiva ainda requer decisão do responsável.

**Não atirar hardware para cima dos problemas. Resolver os problemas por engenharia.**
