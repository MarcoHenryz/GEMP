# BOCA local — setup de teste (maratona estilo SBC)

Registro de como subir o BOCA (Board of Contest Administration) localmente via Docker pra testar o fluxo de uma competição estilo maratona SBC/ICPC: cadastro de problema, perspectiva competidor, perspectiva controle/juiz, e balões.

> Sessão de teste foi destruída no final (containers removidos). Este documento é o "como refazer do zero" com as lições aprendidas — já corrige os erros que cometemos na primeira tentativa.

## Pré-requisitos

- Docker instalado e daemon rodando.
- Usuário no grupo `docker` (senão todo comando pede sudo):
  ```bash
  sudo usermod -aG docker $USER
  sudo systemctl enable --now docker
  # depois: logout/login, ou `newgrp docker` na sessão atual
  ```

## 1. Subir banco (Postgres)

BOCA (imagem `decomp/boca`) espera um Postgres externo. O init script do container faz `psql -U bocauser` **sem `-d`**, o que no Postgres conecta por padrão num banco com o **mesmo nome do usuário**. Por isso o banco precisa se chamar `bocauser` (não `boca`, não `postgres`):

```bash
docker network create boca-net

docker run -d --name boca-db --network boca-net \
  -e POSTGRES_USER=bocauser \
  -e POSTGRES_PASSWORD=bocapass \
  -e POSTGRES_DB=bocauser \
  postgres:13
```

## 2. Subir o BOCA

```bash
docker pull decomp/boca

docker run -d --name boca --network boca-net -p 8000:80 --privileged \
  -e DBHOST=boca-db -e DBPASS=bocapass \
  decomp/boca
```

**Por que `--privileged`:** o BOCA roda o código enviado pelos competidores dentro de um jail (`/usr/sbin/boca-createjail`, baseado em debootstrap) usando `mount` e o binário `safeexec`. Sem privilégios estendidos o container não consegue montar o jail — toda submissão falha com `runtime error` e o log mostra `mount: permission denied` / `safeexec: No such file or directory`. **Suba já com `--privileged` desde o início.**

Primeiro boot demora (debootstrap baixando pacotes Ubuntu antigos pro jail) — alguns minutos. Acompanhar:

```bash
docker logs -f boca
```

Esperar aparecer `Starting apache...` / responder HTTP 200:

```bash
until curl -s -o /dev/null -w "%{http_code}" http://localhost:8000/boca/ | grep -q 200; do sleep 5; done
```

## ⚠️ Gotcha importante: nunca recriar o container `boca` sem backup

O `init.sh` do container decide se é "primeiro boot" checando se existe a linha `bdserver=...` no `/etc/boca.conf` **dentro do próprio container**. Esse arquivo não é persistido — então **qualquer `docker rm` + `docker run` do container `boca` (mesmo apontando pro mesmo Postgres) dispara de novo o `createdb.php`, que DROPA o banco inteiro** (contest, problemas, usuários, submissões, tudo).

Foi exatamente isso que aconteceu nesta sessão: container foi recriado só pra adicionar `--privileged` e perdemos tudo que tinha sido configurado.

**Antes de recriar o container `boca` por qualquer motivo, fazer backup:**

```bash
docker exec boca-db pg_dump -U bocauser -d bocadb -F c -f /tmp/bocadb.dump
docker cp boca-db:/tmp/bocadb.dump ./bocadb.dump
```

Restaurar depois (se precisar):

```bash
docker cp ./bocadb.dump boca-db:/tmp/bocadb.dump
docker exec boca-db pg_restore -U bocauser -d bocadb --clean -F c /tmp/bocadb.dump
```

## 3. Login inicial

URL: `http://localhost:8000/boca/`

- **user:** `system`
- **pass:** `boca`

Esse é o superusuário padrão do BOCA — cria contests, não gerencia problemas diretamente.

## 4. Criar o contest

Como `system`: criar novo contest (nome, horário de início, duração). O BOCA cria automaticamente um usuário `admin` (tipo `admin`) vinculado a esse contest, com senha gerada que não fica visível depois.

**Resetar a senha do admin pra algo conhecido**, direto no banco (hash é sha256 puro, sem salt):

```bash
# sha256("boca") = 7ab2d6e73d6ed4fb40fc1f97f051a183d01c3f469255b841a1cb529699310d28
docker exec boca-db psql -U bocauser -d bocadb -c \
  "update usertable set userpassword='7ab2d6e73d6ed4fb40fc1f97f051a183d01c3f469255b841a1cb529699310d28' where contestnumber=1 and username='admin';"
```

Login do admin agora: `admin` / `boca`, selecionando o contest certo no dropdown da tela de login.

## 5. Cadastrar problemas

Login como `admin` → aba **Problems** → **Add problem**. Campos principais:

- **Basename**: identificador curto (ex: `abacaxi`, `soma`)
- **Full name**: nome completo
- **Color**: cor do balão, formato `#RRGGBB` (ex: `#FF0000` vermelho)
- **Time limit**: segundos
- **probleminput** (upload): um **.zip** com a estrutura:
  ```
  compile/<ext>     # script de compilação por linguagem (c, cpp, java, pas)
  run/<ext>         # script de execução
  compare/<ext>     # script de comparação de saída
  limits/<ext>      # limites por linguagem
  description/      # problem.info + arquivo de enunciado (txt/pdf)
  input/<nome>       # casos de teste de entrada
  output/<nome>      # saída esperada correspondente
  ```
- **problemdesc**: PDF do enunciado (opcional pra teste)
- **problemsol**: solução de referência (opcional)

O BOCA já vem com pacotes de exemplo prontos dentro da própria imagem (compile/run/compare já configurados — só trocar input/output e description):

```bash
docker cp boca:/var/www/boca/doc/problemexamples/abacaxi.zip ./abacaxi.zip
# outros exemplos disponíveis: bits.zip, formiga.zip, multas.zip, problemtemplate.zip
```

**Não dá pra importar problema direto de outro judge** (Beecrowd/URI, Codeforces etc) — não existe integração automática. E reusar os casos de teste do Beecrowd especificamente viola os termos de uso deles (conteúdo deles, não é liberado pra redistribuir). Pra local/teste tanto faz, mas pra competição real: ou escreve problema próprio, ou usa banco liberado (ex: problemas antigos de regionais ICPC Brasil/SBC, disponibilizados pra treino/reuso).

### Exemplo: problema trivial A+B (pra garantir um AC fácil de testar)

Reaproveitando os scripts compile/run/compare do `abacaxi.zip`, só trocando description/input/output:

```bash
mkdir -p soma/{compile,run,compare,description,input,output,limits}
unzip -p abacaxi.zip compile/c   > soma/compile/c
unzip -p abacaxi.zip compile/cpp > soma/compile/cpp
unzip -p abacaxi.zip compile/java > soma/compile/java
unzip -p abacaxi.zip compile/pas > soma/compile/pas
unzip -p abacaxi.zip run/c       > soma/run/c
unzip -p abacaxi.zip run/cpp     > soma/run/cpp
unzip -p abacaxi.zip run/java    > soma/run/java
unzip -p abacaxi.zip compare/c   > soma/compare/c
unzip -p abacaxi.zip compare/cpp > soma/compare/cpp
unzip -p abacaxi.zip compare/java > soma/compare/java
unzip -p abacaxi.zip limits/c    > soma/limits/c
unzip -p abacaxi.zip limits/cpp  > soma/limits/cpp
unzip -p abacaxi.zip limits/java > soma/limits/java

echo "Leia dois inteiros A e B e imprima a soma A+B." > soma/description/soma.txt
printf 'basename=soma\nfullname=Soma A+B\ndescfile=soma.txt\n' > soma/description/problem.info

printf '2 3\n'  > soma/input/1
printf '5\n'    > soma/output/1
printf '10 20\n' > soma/input/2
printf '30\n'   > soma/output/2

cd soma && zip -r ../soma.zip . && cd ..
```

Upload `soma.zip` no campo `probleminput` ao criar o problema `B — Soma A+B`.

## 6. Cadastrar usuários

Admin → aba **Users** → **Add user** (não usar o campo de import pra só 1-2 usuários — isso é pra importar listas grandes via arquivo `.txt`; formato documentado dentro do próprio container em `/var/www/boca/doc/import-user.txt`).

- 1 usuário tipo **team** (competidor)
- 1 usuário tipo **judge** (corretor manual, caso autojudge não resolva algo)

Formato do arquivo de import, se precisar cadastrar vários de uma vez:

```
[user]
usernumber=1
usersitenumber=1
userfullname=[PUC-SP A] Team A
usertype=team
userpassword=boca123

usernumber=2001
usersitenumber=1
username=judge1
usertype=judge
userfullname=Juiz 1
userpassword=boca123
```

## 7. Testar o fluxo

**Lado competidor** (`http://localhost:8000/boca/`, login do time):
- aba Runs/Submit → escolhe problema → upload do código fonte → envia.

**Lado controle:**
- Se autojudge estiver ativo (ele já roda automaticamente dentro do container — processo `boca-autojudge` em background), a submissão é corrigida sozinha em segundos.
- Se não: judge loga e corrige manualmente a fila de runs pendentes.
- Quando aceita pela primeira vez: sistema registra, e a aba de impressão de balão fica disponível pro staff (nome do time + cor do problema).

Verificar status de uma submissão direto no banco (útil pra debugar sem ficar dando refresh na tela):

```bash
docker exec boca-db psql -U bocauser -d bocadb -c \
  "select runnumber, usernumber, runproblem, runstatus, runanswer, autoanswer from runtable order by runnumber desc limit 5;"
```

Ver stdout/stderr de uma tentativa de autojudge que falhou (campos são large objects):

```bash
docker exec boca-db psql -U bocauser -d bocadb -c \
  "select lo_get(autostderr) from runtable where runnumber=<N>;"
# o resultado vem em hex (\x...), decodificar com:
python3 -c "print(bytes.fromhex('<hex sem o \\x inicial>').decode())"
```

## 8. Derrubar tudo no final

```bash
docker rm -f boca boca-db
docker network rm boca-net
```

(Sem volumes nomeados nesta sessão — ao remover os containers os dados do banco também somem. Se quiser persistir entre sessões, adicionar `-v bocadb-data:/var/lib/postgresql/data` no container `boca-db`.)

## Resumo rápido (comandos em sequência, do zero)

```bash
# grupo docker (uma vez só)
sudo usermod -aG docker $USER && sudo systemctl enable --now docker
newgrp docker

# subir stack
docker network create boca-net
docker run -d --name boca-db --network boca-net \
  -e POSTGRES_USER=bocauser -e POSTGRES_PASSWORD=bocapass -e POSTGRES_DB=bocauser \
  postgres:13
sleep 5
docker run -d --name boca --network boca-net -p 8000:80 --privileged \
  -e DBHOST=boca-db -e DBPASS=bocapass \
  decomp/boca

# esperar subir
until curl -s -o /dev/null -w "%{http_code}" http://localhost:8000/boca/ | grep -q 200; do sleep 5; done

# login inicial: system / boca em http://localhost:8000/boca/
```
