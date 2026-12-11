# Modelo de ameaças e fronteiras de confiança — v1.7

O demonstrador processa posições e pedidos de pesquisa não confiáveis. Os ativos são a integridade dos resultados, a disponibilidade do host, a integridade dos componentes distribuídos e os recursos do equipamento. A aplicação não guarda credenciais nem exige uma rede. A sessão de jogo é volátil; não se promete recuperação de uma partida após perda de energia.

## Fronteiras

1. O host de desenvolvimento carrega componentes de um diretório local confiável. Não é uma fronteira de segurança.
2. A ferramenta `authenticated.py` recebe uma chave pública Ed25519 confiável por um canal independente. Valida a assinatura do manifesto, verifica SHA-256 dos bytes do executável e da biblioteca escolhida e só executa uma cópia privada. Não aceita ficheiros especiais, symlinks nem componentes acima do limite. A chave privada não é distribuída.
3. O worker assinado impõe limites de memória/CPU e instala um filtro seccomp com política de chamadas permitidas. O filtro entra em vigor **depois de dlopen**, antes da pesquisa. Não permite abrir ficheiros, criar sockets, executar programas ou criar processos nessa fase. Se a instalação falhar, o modo seguro recusa a pesquisa.
4. A supervisão limita tempo, saída e memória e valida formato. A execução é num processo separado, com stdin nulo e ambiente reduzido no modo autenticado. O supervisor de desenvolvimento pode recuperar para `root` apenas quando a avaliação é equivalente; o modo autenticado não faz fallback para código não autenticado.
5. A interface X11 e o adaptador UCI são clientes experimentais locais. Mantêm o módulo HOT durante a sessão. Não usam ainda a fronteira autenticada de execução; não são destinados a ficheiros, módulos ou ambientes hostis.

## Evidência e risco residual

| Ameaça | Controlo e evidência | Risco residual |
|---|---|---|
| Adulteração de host/módulo/manifesto | Assinatura Ed25519, digest SHA-256, testes de adulteração, chave incorreta | Custódia, rotação e revogação de chaves; rollback de versão assinada |
| Ficheiros especiais e symlinks | Abertura sem seguir symlinks, verificação de ficheiro regular, limites | Ataques por utilizador com mesma identidade, substituição de diretório/OS |
| Entradas inválidas | FEN limitada, verificação de regras, 250 mutações determinísticas, UBSan em subset | Fuzzing de cobertura e auditoria formal não concluídos |
| Worker excessivo | RLIMIT_AS/CPU/FSIZE, timeout, resposta limitada; probes reais | Consumo de recursos dentro de limites, latência sob pressão |
| Acesso a ficheiros/rede após load | Seccomp default-deny, seis probes de chamadas negadas | Inicializadores de bibliotecas antes do filtro, kernel comprometido, canais laterais |
| Resultado incorreto | Perft publicado, equivalência e validação de estrutura; UI/UCI revalidam a legalidade via regras do motor | Não existe prova matemática da pesquisa nem verificador de todas as respostas independente; módulo assinado malicioso continua possível |
| Falha de componente | Supervisor de desenvolvimento testado com ausência, timeout e falha dupla | Recuperação autenticada e persistência de partidas pendentes |
| Dependência comprometida | Módulos e host assináveis, ausência de rede obrigatória, fontes auditáveis | Compilador, loader, bibliotecas do SO e ferramenta OpenSSL continuam na TCB; falta build reproduzível e SBOM completa |

Não confundir assinatura com ausência de vulnerabilidades, nem sandbox de pesquisa com isolamento de todo o carregamento. A política de segurança foi documentada publicamente; não depende de obscuridade. As garantias atuais restringem-se às ameaças e aos testes especificados. Não está autorizado uso em produção com componentes não confiáveis.
