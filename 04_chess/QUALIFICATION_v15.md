# Qualificação v1.5 — pesquisa de xadrez

## Decisões e resultados

- `root`: janela alpha-beta na raiz. A primeira jogada estabelece um limite; cada seguinte só precisa de provar que o supera. Um resultado fail-low nunca substitui o incumbente, preservando o desempate. Não altera a função objetivo.
- `tactical`: quiescence limitada a quatro meios-lances adicionais; capturas, promoções e evasões de xeque. No horizonte final usa avaliação estática, mesmo em xeque. Não é uma garantia de qualidade competitiva.
- `positional`: acrescenta prémios inteiros de avanço de peões e centralização de cavalos/bispos. É uma heurística inicial, não calibrada. Não comparar a sua latência como se calculasse o mesmo resultado.
- As três variantes são bibliotecas independentes, mantidas em disco, carregadas a pedido e descarregadas. A política automática escolhe apenas variantes equivalentes à referência material.
- `bench_v15.py` mede mediana de três amostras rotacionadas, incluindo carga/descarga, e RSS máximo do processo via GNU time. Não mede joules. RSS inclui host e bibliotecas; não é requisito mínimo certificado.
- Na posição inicial P4: minimax 373.719693 ms / 206604 nós; alpha-beta 21.375770 ms / 12223 nós; root 3.708851 ms / 1441 nós. Todas as variantes equivalentes retornam 0,b1c3. RSS mediano 1664 KiB para base, ab e root; TT 6144 KiB. Resultados específicos desta máquina e carga.

```mermaid
flowchart LR
 A[Build 7 bibliotecas] --> B[Testes de equivalência]
 B --> C[Benchmark de 5 variantes equivalentes]
 C --> D[policy.h: root]
 D --> E[Host auto]
 E --> F[Carregar, pesquisar, descarregar]
 A --> G[Tactical e positional: seleção explícita]
```

## Reproduzir

```sh
sh build.sh
python3 test.py
python3 test_extended.py
python3 test_v15.py
python3 bench_v15.py
sh build.sh
```

113 verificações aprovadas (36+38+39); seleção auto verificada adicionalmente. UBSan: 36 testes básicos passaram, execução subsequente excedeu o limite da ferramenta; não qualificada integralmente nesta revisão.

## Marcos e artigos

CHESS-05 e 06: protótipos testados em casos básicos; força de jogo não qualificada. CHESS-08: seleção por latência entre cinco variantes equivalentes, não inclui energia ou residência HOT. CHESS-10: RSS medido e comparação de cache; gestão adaptativa pendente. CHESS-02 continua parcial; CHESS-07, 09, 11–15 não concluídos. A matriz integral anterior em QUALIFICATION.md continua válida, com evidência adicional para artigos 2–4, 7–10, 13–14 e 25. Artigo 11 permanece sem medição energética. Artigos 15–24 não recebem qualificação de segurança adicional: DLL não é sandbox, autenticação e recuperação continuam pendentes. Não houve alteração normativa.
