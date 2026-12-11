# Qualificação v1.6 — 11 dezembro 2026

A revisão corrige a diretiva de pré-processamento que impedia a compilação. O motor híbrido conserva a matriz canónica e mantém máscaras por peça, atualizadas pela função put(). Não é um motor integralmente bitboard: a geração e deteção de ataques ainda recorrem à matriz. O objetivo é medir uma alteração incremental sem comprometer a correção.

## Evidência nesta revisão
Linux x86_64; AMD EPYC 9V74 80-Core Processor (um thread de computação). Compilação das oito bibliotecas e host concluída. 144 verificações aprovadas (36+38+39+26+5), com sobreposição entre suites. Despacho automático verificado separadamente. A comparação de resultados inclui três posições, perft publicado e equivalência de pesquisa com root; não prova correção universal.

Na posição inicial P4, medianas de três execuções: base 313,573 ms, root 4,206 ms, bitboard 3,520 ms. 89,09× vs base e 1,19× vs root; 1 441 nós para root e bitboard, 206 604 para base; 1 664 KiB de RSS mediano para as três variantes. A política de build selecionou bitboard nas três cargas agregadas. O hardware difere do indicado nas revisões anteriores; não comparar tempos absolutos entre revisões como evolução isolada do software.

O supervisor opcional executa uma pesquisa num processo filho, com limites de CPU, memória virtual e tempo. Valida a forma da resposta e tenta root se uma variante equivalente falhar. Cinco verificações incluem biblioteca ausente, entrada inválida, timeout, sucesso e falha dupla simulada. Não valida a legalidade da jogada devolvida por um módulo malicioso, não autentica bibliotecas e não constitui sandbox. Python apenas é necessário para este supervisor opcional e ferramentas de desenvolvimento, não para o host nativo.

## Marcos CHESS-01 a CHESS-15
- 01: minimax e alpha-beta testados.
- 02: bitboards híbridos testados; representação integral e ataques bitboard pendentes.
- 03: tabela de transposições testada; vantagem dependente do workload.
- 04: pesquisa progressiva testada; deadline cooperativo, não garantia hard real-time.
- 05: quiescence limitada testada; qualidade não qualificada.
- 06: avaliação posicional inicial; calibração pendente.
- 07: host C / motor C++; motores alternativos noutras linguagens não comparados.
- 08: seleção automática em build por latência testada; energia, perfis representativos e residência HOT pendentes.
- 09: x86_64 testado; SIMD e outras arquiteturas não qualificados.
- 10: RSS e cache limitada testados; gestão adaptativa pendente.
- 11: supervisor e fallback testados; autenticação, isolamento e recuperação completa pendentes.
- 12: energia não medida: /sys/class/powercap indisponível neste ambiente.
- 13: interface gráfica nativa pendente.
- 14: comparação com motores competitivos pendente; Stockfish não instalado.
- 15: avaliação de lacunas realizada; qualificação integral NÃO concluída.

Nenhuma regra constitucional é alterada. O resultado de CHESS-15 é um gate aberto, não uma certificação. Para fechar: completar regras de empate e interface, validação de força de jogo, isolamento e autenticação, auditoria e fuzzing, testes em Windows/ARM/RISC-V e hardware limitado, medir joules por tarefa e repouso com instrumentação real, e obter aprovação normativa.

## Reproduzir
```sh
sh build.sh
python3 test.py
python3 test_extended.py
python3 test_v15.py
python3 test_v16.py
python3 test_supervisor.py
python3 bench_v16.py
sh build.sh
```
