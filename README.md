# Segurança Cibernética — atividades

Laboratórios da disciplina de Segurança (IFSP). Todo o material aqui é
**educacional**: os exploits rodam contra alvos propositalmente vulneráveis, em
ambiente isolado e com as proteções do SO desligadas de propósito. Não usar
fora de um ambiente de estudo controlado.

## Atividades

### `buffer-overflow-shellcode/`
Buffer overflow com injeção de shellcode e escalonamento de privilégio.

- `vuln2.c` — alvo: `func()` com `char buf[100]` e `strcpy(buf, argv[1])` sem
  checagem de tamanho.
- `shellcode.asm` — shellcode de 34 bytes: `setuid(0)` + `sub esp,0x40` +
  `execve("/bin//sh")`, sem bytes nulos.
- `comando.sh` — varredura de endereços de retorno candidatos.
- `passo a passo injetcion.txt` — roteiro completo (do `adduser` ao shell root).
- `teoria.txt` — teoria: pilha, endereço de retorno, NOP sled, SUID, ASLR/NX/canary.

Payload de 116 bytes = 78 NOPs + 34 shellcode + 4 endereço de retorno.

Compilação (proteções desligadas, 32-bit, pilha executável):

```bash
gcc vuln2.c -o vuln -fno-stack-protector -m32 -z execstack
# binário SUID root:
sudo chown root:test vuln && sudo chmod 550 vuln && sudo chmod u+s vuln
# desligar ASLR:
echo 0 | sudo tee /proc/sys/kernel/randomize_va_space
```

### `layout-memoria/`
- `aula30.c` — imprime os endereços das regiões do processo (text, data, bss,
  heap, pilha, argumentos/ambiente).
- `vuln.c` — overflow mais simples: redirecionar o retorno de `echo()` para a
  `secretFunction()`.

### `spring4shell/`
- `docker-compose.yml` — sobe um container vulnerável ao **Spring4Shell**
  (CVE-2022-22965), imagem `vulfocus/spring-core-rce-2022-03-29`, na porta 8080.

```bash
cd spring4shell && docker compose up -d
```

## Observações

- Os binários compilados e os arquivos-lixo root (`kernel`, `proc`, `sys`,
  `randomize_va_space`) estão no `.gitignore`.
- Reative o ASLR depois dos testes: `echo 2 | sudo tee /proc/sys/kernel/randomize_va_space`.
