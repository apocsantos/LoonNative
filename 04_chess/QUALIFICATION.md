# CHESS — Qualificação experimental v1.4

## Decisões técnicas

- Preservar minimax como oráculo comparativo; alpha-beta elimina ramos matematicamente irrelevantes. A raiz mantém janela completa por jogada para preservar desempate determinístico.
- Máscara de ocupação de 64 bits auxilia a enumeração de peças; o array mantém-se canónico. A implementação usa builtin GCC/Clang, não constitui uma representação bitboard integral.
- A tabela direta tem 16 384 entradas, estado integral para confirmar igualdade (sem confiar apenas no hash), profundidade e ply. Guarda somente valores exatos. Alocada por tarefa e libertada no fim; a memória adicional não é imposta às outras variantes.
- Iterative deepening publica apenas uma profundidade terminada. Verifica relógio a cada 256 nós; prazo soft, não garantia de tempo real. O wrapper Linux aplica limites externos; não é sandbox.
- ABI v2 consultada antes da execução; FEN exige seis campos, valida contadores, reis, roque e xeque do lado que acabou de jogar. Não prova alcançabilidade nem elimina todas as entradas semanticamente inválidas. O ABI ainda depende de plataforma e modelo de dados.
- O build produz quatro módulos. `qualify.py` compara pontuação e jogada e gera `policy.h`; a seleção automática usa tempos normalizados, não energia. A escolha ab evita a tabela nesta carga.

```mermaid
flowchart LR
  A[Workloads] --> B[Benchmark 4 variantes]
  B --> C[policy.h]
  C --> D[Host auto]
  D --> E[dlopen da variante]
  E --> F[Pesquisa limitada]
  F --> G[Resultado validado nos testes]
  G --> H[dlclose]
```

## Marcos

| Marco | Estado | Evidência / trabalho restante |
|---|---|---|
| 01 Minimax/AB | Testado | Perft e equivalência. |
| 02 Bitboards | Parcial | Máscara de ocupação; ataques e estado integral ainda por implementar. |
| 03 TT | Testado experimentalmente | Tabela exata limitada; não selecionada neste perfil. |
| 04 Iterative deepening | Testado experimentalmente | Prazo soft e profundidade completa. |
| 05 Quiescence | Pendente | Exige nova função objetivo e testes táticos. |
| 06 Avaliação | Pendente | Avaliação material apenas. |
| 07 Multilinguagem | Parcial | Host C, motor C++; outros motores não comparados. |
| 08 Seleção | Parcial | Política de latência gerada e aplicada, sem energia/PGMR. |
| 09 SIMD/arquiteturas | Pendente | Sem hardware adicional validado. |
| 10 Memória adaptativa | Parcial | Cache opcional limitada, não adaptativa. |
| 11 Segurança/recuperação | Parcial | ABI, FEN, limites, UBSan; autenticação, sandbox, recuperação pendentes. |
| 12 Energia | Bloqueado neste ambiente | Sem powercap/RAPL; medir externamente. |
| 13 GUI | Pendente | CLI apenas. |
| 14 Comparação externa | Pendente | Perft conhecido não equivale a benchmark competitivo. |
| 15 Qualificação | Pendente | Não declarar conformidade. |

## Artigos: atualização de evidência

| Artigo | Estado v1.4 |
|---|---|
| 1 | Contrato e variantes, sem prova multiplataforma. |
| 2 | C/C++/Python; não comparação de linguagens do algoritmo. |
| 3 | Host e motor separados; decomposição adicional depende de complexidade. |
| 4 | Carregamento/descarregamento por pedido testado; residência física não garantida. |
| 5 | ABI versionada; negociação e testes entre toolchains pendentes. |
| 6 | Linux GCC; portabilidade pendente. |
| 7 | Quatro variantes comparadas; seleção baseada em latência. |
| 8 | Sem GPU/serviço residente; RSS não medido. |
| 9 | Comparação no mesmo hardware. |
| 10 | Código e decisões documentados; revisão independente pendente. |
| 11 | Energia não medida. |
| 12 | Nenhuma alteração às regras; lacunas explícitas. |
| 13 | Política de seleção implementada, frequência e residência HOT não implementadas. |
| 14 | Variantes em disco. |
| 15 | Não qualificado; segurança prevalece. |
| 16 | Erros, limites e UBSan; fault injection incompleta. |
| 17 | Última profundidade completa; fallback de biblioteca não implementado. |
| 18 | Operações puras repetíveis; recuperação persistente não demonstrada. |
| 19 | Limites de processo, não sandbox/menor privilégio efetivo. |
| 20 | Sem rede no motor, contratos pequenos; não prova segurança. |
| 21 | Sem obscuridade como defesa. |
| 22 | Fontes, testes, decisões e resultados disponíveis. |
| 23 | TCB inclui OS, loader, libc, libstdc++; não auditada. |
| 24 | Validação e limites; C/C++ não garante segurança de memória. |
| 25 | 76 checks, 74 com UBSan; fuzzing, auditoria, ameaças completas pendentes. |

## Protocolo para fechar os marcos

Executar em hardware antigo e ARM/RISC-V/Windows, com build nativo, comparar contra motor independente (mesma posição, regra, profundidade ou orçamento de tempo e força de jogo). Medir joules com medidor externo ou contador calibrado, RSS com ferramentas do OS, latência p50/p95/p99 e consumo em repouso; publicar valores brutos, temperatura e configuração. Testar corrupção, timeout, biblioteca ausente/incompatível, falhas de processo, esgotamento de recursos, recuperação e módulos autenticados. Implementar fronteira de isolamento real para dados não confiáveis antes de uso exposto. Validar UX com interface nativa e regras completas. Nenhum marco pendente pode ser dado como concluído só por documentação.
