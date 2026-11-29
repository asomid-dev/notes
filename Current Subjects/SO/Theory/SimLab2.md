# Apunts Generals de Laboratori: Sistemes Operatius (Sessions S4 a S7)

Aquest document constitueix el manual integrat de desenvolupament i referència tècnica per a les sessions de laboratori **S4, S5, S6 i S7** de l'assignatura de **Sistemes Operatius (FIB - UPC)**. Cobreix des dels mecanismes de comunicació per esdeveniments (senyals) i sincronització de processos, fins a la gestió de la memòria lògica/física, estructures d'Entrada/Sortida del nucli, canalitzacions (pipes anònimes i FIFOs) i el vademècum complet de crides a sistema.

## 1. Sessió 4: Comunicació de Processos i Gestió de Senyals (Signals)

Un **senyal** és una notificació asíncrona enviada pel nucli o per un altre procés per informar d'un esdeveniment per programari o de maquinari.

### 1.1 Estructures Internes del Nucli i Bitmaps de Senyals

Dins del **PCB (Process Control Block)** de cada procés, el nucli Linux manté tres estructures de dades essencials:

1. **Taula de Tractaments (Action Table)**: Matriu que associa a cada tipus de senyal l'acció a executar (`SIG_DFL`, `SIG_IGN` o la direcció d'una funció _handler_ d'usuari).
2. **Màscara de Senyals Bloquejats (Blocked Signals Mask)**: Conjunt de senyals que el procés ha decisiu retenir temporalment.
3. **Bitmap de Senyals Pendents (Pending Signals Bitmap)**: Mapa de bits on cada bit indica si hi ha un senyal d'un tipus concret pendent de lliurament.

**Regla fonamental dels Bitmaps**: El nucli només disposa d'**1 bit per tipus de senyal** als senyals POSIX estàndard. Si un senyal està bloquejat i s'envia 10 vegades al mateix procés, el bit corresponent es manté a `1`. En desbloquejar el senyal, el handler **només s'executarà 1 vegada**. Els senyals no s'acumulen ni s'encauen.

Senyals no bloquejables ni reprogramables:

- `**SIGKILL**` **(9)**: Finalització immediata i incondicional del procés executada pel nucli.
- `**SIGSTOP**` **(19)**: Atura l'execució del procés (estat _STOPPED_).

### 1.2 Reprogramació amb `sigaction()` i `struct sigaction`

Per modificar la resposta d'un procés davant un senyal s'utilitza la crida a sistema `sigaction`:

```c
struct sigaction {
    void (*sa_handler)(int); // Funció handler, SIG_DFL o SIG_IGN
    sigset_t sa_mask;        // Senyals bloquejats addicionalment DURANT la rutina
    int sa_flags;            // Opcions de comportament (SA_RESTART, SA_RESETHAND)
    void (*sa_sigaction)(int, siginfo_t *, void *); // Si s'activa SA_SIGINFO
};
```

- `**sa_handler**`:
    - `SIG_DFL`: Executa l'acció per defecte del nucli (avortar, ignorar, aturar o generar _core dump_).
    - `SIG_IGN`: Ignora el senyal.
    - `funció_usuari`: Funció amb capçalera `void nom_funcio(int s);` on `s` rep el número del senyal.
- `**sa_mask**`: Defineix els senyals afegits automàticament a la màscara de bloquejats **només mentre s'executa el handler**. El propi senyal que s'està tractant es bloqueja automàticament per evitar reentrades recursives.
- `**sa_flags**`:
    - `0`: Comportament POSIX estàndard.
    - `SA_RESTART`: Reinicia automàticament les crides a sistema bloquejants (com `read` o `waitpid`) si s'interrompen per un senyal.

### 1.3 Bloqueig i Sincronització Segura: `sigprocmask()` i `sigsuspend()`

#### Manipulació de la Màscara: `sigprocmask()`

```c
int sigprocmask(int how, const sigset_t *set, sigset_t *oldset);
```

- `**SIG_BLOCK**`: Afegeix els senyals de `set` als bloquejats actuals (`mascara |= set`).
- `**SIG_UNBLOCK**`: Elimina els senyals de `set` dels bloquejats (`mascara &= ~set`).
- `**SIG_SETMASK**`: Assigna directament `set` com la nova màscara (`mascara = set`).

Funcions auxiliars de `sigset_t`: `sigemptyset(&set)`, `sigfillset(&set)`, `sigaddset(&set, signum)`, `sigdelset(&set, signum)`.

#### Sincronització Atòmica sense Condicions de Carrera: `sigsuspend()`

L'ús de `pause()` genera condicions de carrera si el senyal s'envia abans d'executar la crida. `**sigsuspend()**` resol aquest problema de forma atòmica:

1. Es bloqueja el senyal desitjat prèviament amb `sigprocmask(SIG_BLOCK, ...)`. Si arriba l'esdeveniment, queda guardat al bitmap de **pendents**.
2. Es prepara una màscara d'espera (`mask_suspend`) on el senyal desitjat estigui **desbloquejat**.
3. Es crida `sigsuspend(&mask_suspend)`: El nucli intercanvia la màscara, adorm el procés i processa el senyal en una **única operació indivisible**.

```c
sigset_t mask_block, mask_suspend;
struct sigaction sa;

// 1. Configurar handler
sigemptyset(&sa.sa_mask);
sa.sa_flags = 0;
sa.sa_handler = f_handler;
sigaction(SIGALRM, &sa, NULL);

// 2. Bloquejar el senyal abans de programar l'esdeveniment
sigemptyset(&mask_block);
sigaddset(&mask_block, SIGALRM);
sigprocmask(SIG_BLOCK, &mask_block, NULL);

alarm(2); // Programar temporitzador

// 3. Esperar de forma atòmica descomponent la màscara
sigfillset(&mask_suspend);
sigdelset(&mask_suspend, SIGALRM); // Desbloquejar ÚNICAMENT SIGALRM
sigsuspend(&mask_suspend);

// 4. Un cop tractat, restaurar la màscara normal
sigprocmask(SIG_UNBLOCK, &mask_block, NULL);
```

### 1.4 Herència i Protecció de Senyals

| Component de Senyals       | Creació amb `fork()` (Fill)                          | Mutació amb `execlp()`                                                                                                      |
| -------------------------- | ---------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------- |
| **Taula de Tractaments**   | **Heretada**: Còpia idèntica dels handlers del pare. | **Restaurada a** `**SIG_DFL**`: Els handlers personalitzats es perden (el codi ja no existeix). Els `SIG_IGN` es conserven. |
| **Màscara de Bloquejats**  | **Heretada**: Còpia exacta de la màscara del pare.   | **Conservada**: Es manté intacta.                                                                                           |
| **Bitmap de Pendents**     | **Buit**: S'esborren els senyals pendents.           | **Conservat**: Es mantenen els senyals pendents.                                                                            |
| **Temporitzador d'Alarma** | **Nul (0)**: Les alarmes no s'hereden.               | **Conservat**: El temps restant de `alarm()` es manté.                                                                      |

- **Protecció entre Usuaris**: Un procés només pot enviar senyals (via `kill()`) a processos que pertanyin al mateix Usuari Real/Efectiu (UID). Si s'intenta enviar a un procés d'un altre usuari, la crida falla amb `EPERM` (_Operation not permitted_).

## 2. Sincronització de Processos i Recollida d'Estat (`waitpid`)

### 2.1 Processos Zombie i Huérfanos

- **Zombie (defunct)**: Estat en què un procés fill ha executat `exit()`, però el pare **encara no ha executat** `**wait**` **o** `**waitpid**`. Les seves pàgines de memòria s'alliberen, però el seu **PCB roman al nucli** per guardar el codi de sortida.
- **Huérfano (Orfe)**: Procés el pare del qual mor abans que ell. El procés `**init**` **(PID 1)** o un gestor de subreaper adopta automàticament el fill orfe i n'executa el `waitpid` quan finalitza.

### 2.2 La Crida `waitpid()` i les Macros de Diagnòstic

```c
pid_t waitpid(pid_t pid, int *status, int options);
```

- `**pid**`: `> 0` (espera un fill concret) o `-1` (espera qualsevol fill).
- `**options**`: `0` (bloquejant) o `**WNOHANG**` (no bloquejant: retorna `0` immediatament si cap fill ha mort).

#### Interpretació de l'Estat (`status`):

1. `**WIFEXITED(status)**`: Cert si el fill ha acabat voluntàriament (`exit` o `return`).
    - `**WEXITSTATUS(status)**`: Extreu els 8 bits inferiors del codi de sortida.
2. `**WIFSIGNALED(status)**`: Cert si el fill ha estat terminat per un senyal no capturat.
    - `**WTERMSIG(status)**`: Extreu el número de senyal que ha matat el fill.

#### Neteja No Bloquejant de Fills en Handler `SIGCHLD`:

```c
void handler_sigchld(int s) {
    int status;
    pid_t pid;
    // Netejar TOTS els fills morts pendents sense bloquejar-se
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            // Procés acabat voluntàriament
        } else if (WIFSIGNALED(status)) {
            // Procés mort per senyal
        }
    }
}
```

## 3. Sessió 5: Gestió de Memòria i Memòria Dinàmica

### 3.1 Paginació i Suport Hardware (MMU i TLB)

- **Adreça Lògica**: Adreça virtual utilitzada per les instruccions de la CPU.
- **Adreça Física**: Adreça real dels mòduls de la memòria RAM.
- **Pàgina i Marc Físic**: Divisió en blocs de mida fixa (estàndard **4096 bytes = 4 KB**).
- **MMU (Memory Management Unit)**: Hardware que tradueix adreces lògiques a físiques mitjançant la **Taula de Pàgines (Page Table)** del procés.
- **TLB (Translation Lookaside Buffer)**: Memòria cau associativa d'alta velocitat dins de la MMU que guarda les darreres traduccions de pàgina a marc.
- **Fragmentació Interna**: Espai desaprofitat a l'última pàgina quan la memòria sol·licitada no és múltiple de 4 KB.

### 3.2 Regions de Memòria i `/proc/[PID]/maps`

El fitxer `/proc/[PID]/maps` descriu el mapa d'adreces lògiques del procés:

```
00400000-00401000 r--p 00000000 00:2d 10249278  /home/usr/test (.text ro)
00401000-00499000 r-xp 00001000 00:2d 10249278  /home/usr/test (.text rx)
004c7000-004ca000 rw-p 000c6000 00:2d 10249278  /home/usr/test (.data / .bss)
265da000-265fd000 rw-p 00000000 00:00 0         [heap]
7fd52018e000-7fd52018f000 r--p 00000000 00:2d 10249284  [region mmap]
7ffd92c03000-7ffd92c24000 rw-p 00000000 00:00 0         [stack]
```

1. `**.text**`: Codi executable (`r-xp` o `r--p`). Compartit entre instàncies.
2. `**.rodata**`: Constants i cadenes de text literals (`r--p`).
3. `**.data**`: Variables globals i estàtiques inicialitzades (`rw-p`).
4. `**.bss**`: Variables globals i estàtiques no inicialitzades (inicialitzades a 0 pel nucli, `rw-p`).
5. `**[heap]**`: Memòria dinàmica gestionada per `sbrk`/`brk` o `malloc`. Creix cap a adreces altes.
6. `**[stack]**`: Pila de crides, adreces de retorn i variables locals. Creix cap a adreces baixes.
7. **Regions Mapejades (**`**mmap**`**)**: Biblioteques dinàmiques (`.so`), fitxers o blocs d'assignació d'alta mida.

#### Eines d'Inspecció:

- `**nm**`: Mostra els símbols i variables de l'executable amb la seva secció (`T` text, `D` data, `B` bss).
- `**objdump -h**`: Mostra les seccions ELF, les seves mides i adreces de memòria.
- **Compilació Estàtica (**`**gcc -static**`**) vs Dinàmica**: La compilació estàtica inclou tot el codi de la `libc` dins de l'executable (mida molt més gran), mentre que la dinàmica carrega les llibreries compartides `.so` a l'espai d'adreces en temps d'execució via `mmap`.

### 3.3 Memòria Dinàmica (`sbrk` vs `malloc`) i Mapeig (`mmap`)

- `**brk(addr)**` **/** `**sbrk(increment)**`:
    - Crides a sistema que desplacen el _program break_ (el límit superior del _heap_).
    - `sbrk(bytes)` augmenta/disminueix el _heap_ i **retorna la direcció del límit anterior**.
- `**malloc(size)**` **/** `**free(ptr)**`:
    - Funcions de la `**libc**` en espai d'usuari. Gestionen estructures internes per reutilitzar blocs. Per a peticions petites subdivideixen blocs del _heap_ obtinguts via `sbrk`; per a blocs grans (>128 KB) utilitzen `mmap`.
- `**mmap()**` **i** `**munmap()**`:
    - Reserva regions de memòria directament a l'espai lògic o vincula fitxers a memòria.
    - Permisos (`prot`): `PROT_READ`, `PROT_WRITE`, `PROT_EXEC`.
    - Flags (`flags`): `MAP_ANONYMOUS` (memòria pura sense fitxer), `MAP_PRIVATE` (privada amb COW), `MAP_SHARED` (compartida entre processos).

### 3.4 Mecanisme _Copy-on-Write_ (COW) i Fallada de Pàgina

1. En fer `fork()`, el nucli no duplica la RAM física. Copia la Taula de Pàgines del pare al fill **apuntant als mateixos marcs físics**.
2. La MMU marca les pàgines del pare i del fill com de **només lectura (**`**RO**`**)**.
3. Mentre només es llegeixi, pare i fill utilitzen la mateixa RAM.
4. Si un procés intenta escriure, la MMU dispara un `**Page Fault**` **(Fallada de Pàgina)**.
5. El nucli intercepta l'excepció, reserva un **nou marc físic**, hi copia el contingut de la pàgina original, assigna el nou marc amb permisos `RW` al procés escriptor i reaprèn la instrucció.

Si un procés intenta accedir a una adreça no mapejada o sense permisos reals al PCB, el nucli envia un senyal `**SIGSEGV**` (_Segmentation Fault_).

## 4. Sessions 6 i 7: Gestió d'Entrada/Sortida i Dispositius Virtuals

### 4.1 Independència de Dispositius i Dispositius Virtuals

L'sistema operatiu aïlla les aplicacions del maquinari mitjançant la **independència de dispositius**. Tot dispositiu es tracta com un fitxer virtual accessible amb la mateixa interfície (`open`, `read`, `write`, `close`):

- `**/dev/tty**`: Representa el terminal actiu del procés.
- **Redireccions de la Shell**: `>` (redirecciona sortida sobreecomponent), `>>` (redirecciona afegint al final), `<` (redirecciona entrada).

### 4.2 Buffering i Rendiment (`strace`)

- **Lectura caràcter a caràcter**: Fer `read(fd, &c, 1)` executa una crida a sistema per cada byte, generant un cost de canvi de context molt elevat.
- **Lectura buferitzada**: Fer `read(fd, buffer, 256)` escaneja fins a 256 bytes d'un sol cop, reduint dràsticament el nombre de crides a sistema i millorant el rendiment.
- `**strace**`: Eina que monitoritza les crides a sistema executades per un procés (ex: `strace -c ./programa`).

### 4.3 Control d'Errors i Interrupcions (`EINTR` / `SA_RESTART`)

Quan una crida a sistema bloquejant (`read`, `write`, `waitpid`) s'interromp per un senyal capturat:

- La crida falla immediatament retornant `**-1**` i establint `**errno = EINTR**`.
- Si al `sigaction` es va activar el flag `**SA_RESTART**`, el nucli reincideix automàticament la crida a sistema bloquejant un cop acaba el handler, evitant que retorni amb error `EINTR`.

## 5. Estructures Internes d'Entrada/Sortida del Nucli: TC, TFO i Inodes

Linux gestiona la relació entre processos i fitxers/dispositius mitjançant una arquitectura de **tres nivells de taules**:

```
+---------------------------------+
|  Procés (PCB)                   |
|  Taula de Canals (TC) [Virtual] |
|  fd=0, fd=1, fd=2, fd=3...      |
+---------------------------------+
               |
               v (punter a entrada TFO)
+--------------------------------------------------+
|  Taula de Fitxers Oberts (TFO) [Lògica Global]  |
|  - refs (comptador de referències)               |
|  - mode (O_RDONLY, O_WRONLY, O_RDWR)             |
|  - posició_le (offset de lectura/escriptura)    |
|  - ent_ti (punter a la Taula d'Inodes)           |
+--------------------------------------------------+
               |
               v (punter a entrada TI)
+--------------------------------------------------+
|  Taula d'Inodes (TI) [Física Global]             |
|  - refs (comptador de referències)               |
|  - dades_inode (metadades, mida, bloc disc, DD)  |
+--------------------------------------------------+
```

1. **Taula de Canals (TC) / File Descriptor Table**:
    - Privada de cada procés (dins del PCB).
    - Associa un número enter (`fd`) amb un punter a una entrada de la TFO.
    - `open()` i `pipe()` utilitzen el **primer canal lliure** (índex més baix no utilitzat).
2. **Taula de Fitxers Oberts (TFO) / Open File Table**:
    - Global per a tot el sistema.
    - Guarda el **punter/offset actual de lectura/escriptura (**`**posicio_le**`**)**, el mode d'obertura i el comptador de referències (`refs`).
3. **Taula d'Inodes (TI) / Inode Table**:
    - Global per a tot el sistema.
    - Representa l'objecte o fitxer físic a disc/RAM (metadades, permisos, mida i adreces de blocs).

### 5.1 Efecte de les Crides a Sistema sobre les Taules

- `**open(filename, flags)**`: Ocupa el primer canal lliure a la **TC**, crea una **nova entrada a la TFO** (`posicio_le = 0`, `refs = 1`) i carrega o enllaça l'inode a la **TI**.
- `**close(fd)**`: Allibera el canal a la **TC** i decrementa `refs` a la **TFO**. Si `refs == 0`, elimina l'entrada de la TFO i decrementa `refs` a la **TI**.
- `**dup(fd)**` **/** `**dup2(oldfd, newfd)**`: Fica un nou canal a la **TC** que apunta a la **mateixa entrada de la TFO** que l'original i incrementa `refs` a la TFO. Ambdós canals **compartiran el mateix punter de lectura/escriptura (**`**posicio_le**`**)**.
- `**fork()**`: El fill hereta una còpia exacta de la **TC**. Ambdós processos apunten a les mateixes entrades de la **TFO** (incrementant `refs`) i **comparteixen el mateix offset de lectura/escriptura**.
- `**execlp()**`: La **TC**, la **TFO** i la **TI** es conserven intactes (els fitxers oberts continuen oberts en el nou programa).

## 6. Comunicació Interprocés: Pipes Anònimes i Pipes amb Nom (FIFOs)

### 6.1 Pipes Anònimes (Sense Nom): `pipe()`

```c
int pipe(int fd_vector[2]);
```

- `fd_vector[0]`: Descriptor de **lectura**.
- `fd_vector[1]`: Descriptor d'**escriptura**.
- Unidireccional, gestionada per un buffer intern al nucli (64 KB). Només comunica processos emparentats per `fork()`.

#### Exemple de Redirecció i Canalització (`cmd1 | cmd2`):

```c
int fd[2];
pipe(fd);

if (fork() == 0) { // Fill 1: Escriu a la pipe
    dup2(fd[1], 1); // Redirigir stdout (1) a la pipe
    close(fd[0]);   // Tancar lectura no utilitzada
    close(fd[1]);   // Tancar descriptor duplicat
    execlp("ls", "ls", "-l", NULL);
}

if (fork() == 0) { // Fill 2: Llegeix de la pipe
    dup2(fd[0], 0); // Redirigir stdin (0) a la pipe
    close(fd[0]);   // Tancar descriptor duplicat
    close(fd[1]);   // Tancar escriptura no utilitzada
    execlp("wc", "wc", "-l", NULL);
}

// Pare: Tancar TOTS DOS extrems perquè no quedin referències obertes
close(fd[0]);
close(fd[1]);
while (wait(NULL) > 0);
```

### 6.2 Pipes amb Nom (FIFOs): `mkfifo()`

Tenen nom al sistema de fitxers (VFS) i permeten comunicar qualsevol parell de processos sense relació de parentiu.

- Creació en C: `mkfifo("la_meva_fifo", 0666);`
- Obertura amb `open("la_meva_fifo", mode)`:
    - L'obertura és **sincronitzada i bloquejant**: `open(..., O_RDONLY)` es bloqueja fins que un altre procés fa `open(..., O_WRONLY)`, i viceversa.

### 6.3 Regles d'E/S, Bloquejos i Senyal `SIGPIPE`

1. **Lectura (**`**read**`**)**:
    - Si la pipe té dades, llegeix i retorna.
    - Si la pipe està buida i hi ha almenys un escriptor actiu (`refs > 0` d'escriptura a la TFO), `read` **es bloqueja**.
    - Si la pipe està buida i **tots els escriptors han tancat el seu canal**, `read` **retorna 0 (EOF)**.
2. **Escriptura (**`**write**`**)**:
    - Si hi ha espai al buffer, escriu. Si es plena, `write` **es bloqueja**.
    - Si el procés intenta escriure i **tots els lectors han tancat el seu canal**:
        - El nucli envia el senyal `**SIGPIPE**` al procés escriptor (per defecte el mata).
        - Si `SIGPIPE` es captura/ignora, `write` retorna `**-1**` amb `errno = EPIPE`.

**REGLA D'OR CONTRA DEADLOCKS**: Tots els processos han de **tancar absolutament tots els descriptors de pipes no utilitzats**. Si el pare no tanca el canal d'escriptura de la pipe, el fill lector mai no rebrà l'EOF i el programa quedarà bloquejat per sempre.

## 7. Vademècum i Manual de Referència de Crides a Sistema (S4–S7)

### 7.1 Taula Resum de Funcions i Crides a Sistema

|   |   |   |   |
|---|---|---|---|
|Funció / Syscall|Capçaleres (`#include`)|Descripció Curta|Codi de Retorn en Error|
|`fork`|`<unistd.h>`|Duplica el procés creant un fill|Retorna `-1`|
|`execlp`|`<unistd.h>`|Muta el procés carregant un nou binari|Només retorna si falla (`-1`)|
|`exit`|`<stdlib.h>`, `<unistd.h>`|Finalitza la meitat de l'execució del procés|No retorna mai|
|`waitpid`|`<sys/wait.h>`|Espera finalització o canvi d'estat d'un fill|Retorna `-1`, `0` si `WNOHANG`|
|`sigaction`|`<signal.h>`|Configura el handler i opcions d'un senyal|Retorna `-1`|
|`sigprocmask`|`<signal.h>`|Consulta o modifica la màscara de bloquejats|Retorna `-1`|
|`sigsuspend`|`<signal.h>`|Espera atòmicament un senyal desbloquejat|Sempre retorna `-1` (`EINTR`)|
|`kill`|`<signal.h>`, `<sys/types.h>`|Envia un senyal a un procés o grup|Retorna `-1`|
|`alarm`|`<unistd.h>`|Programa un senyal `SIGALRM` en N segons|Retorna segons restants previs|
|`open`|`<fcntl.h>`, `<sys/stat.h>`|Obre o crea un fitxer/dispositiu|Retorna `-1`|
|`close`|`<unistd.h>`|Tanca un descriptor de la TC|Retorna `-1` (`EBADF`)|
|`read`|`<unistd.h>`|Llegeix bytes d'un descriptor a un buffer|Retorna `-1`, `0` en EOF|
|`write`|`<unistd.h>`|Escriu bytes d'un buffer a un descriptor|Retorna `-1`|
|`lseek`|`<unistd.h>`, `<sys/types.h>`|Reposiciona l'offset de L/E a la TFO|Retorna `(off_t)-1`|
|`dup` / `dup2`|`<unistd.h>`|Duplica un descriptor a la TC|Retorna `-1`|
|`pipe`|`<unistd.h>`|Crea una pipe anònima (retorna 2 fds)|Retorna `-1`|
|`mkfifo`|`<sys/stat.h>`|Crea un fitxer de pipe amb nom (FIFO)|Retorna `-1`|
|`sbrk`|`<unistd.h>`|Desplaça el límit del _heap_ (_program break_)|Retorna `(void *)-1`|
|`mmap`|`<sys/mman.h>`|Mapeja regions de memòria anònima o fitxer|Retorna `MAP_FAILED` (`(void*)-1`)|
|`munmap`|`<sys/mman.h>`|Allibera una regió mapejada amb `mmap`|Retorna `-1`|

### 7.2 Fitxes Tècniques Detallades

#### 1. `fork()`

- **Prototip**: `pid_t fork(void);`
- **Paràmetres**: Cap.
- **Retorn**: Al pare retorna el **PID del fill** (>0); al fill retorna `**0**`; en error retorna `**-1**`.
- **Mecanisme**: Duplica el PCB, crea un nou PID, duplica la Taula de Pàgines (amb COW) i incrementa `refs` dels fitxers oberts a la TFO.
- **Exemple**:

```c
pid_t pid = fork();
if (pid < 0) { perror("Error en fork"); exit(1); }
if (pid == 0) { /* Codi del fill */ exit(0); }
/* Codi del pare */
```

#### 2. `execlp()`

- **Prototip**: `int execlp(const char *file, const char *arg0, ..., NULL);`
- **Paràmetres**: `file` (nom de l'executable al PATH), `arg0` (nom per convenció), `...` paràmetres acabats en `(char *)NULL`.
- **Retorn**: No retorna si té èxit. En error retorna `**-1**`.
- **Mecanisme**: Reemplaça el codi, dades, pila i heap pel nou binari. Conserva el PID, la màscara de senyals bloquejats i la TC.
- **Exemple**:

```c
execlp("ls", "ls", "-l", (char *)NULL);
perror("Error execlp");
exit(1);
```

#### 3. `waitpid()`

- **Prototip**: `pid_t waitpid(pid_t pid, int *status, int options);`
- **Paràmetres**: `pid` (PID del fill o `-1`), `status` (punter a enter de sortida), `options` (`0` o `WNOHANG`).
- **Retorn**: PID del fill finalitzat, `0` si s'ha usat `WNOHANG` i cap fill ha acabat, o `-1` en error.
- **Exemple**:

```c
int status;
pid_t pid = waitpid(-1, &status, 0);
if (pid > 0 && WIFEXITED(status)) {
    printf("Fill %d acabat amb exit %d
", pid, WEXITSTATUS(status));
}
```

#### 4. `sigaction()`

- **Prototip**: `int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact);`
- **Paràmetres**: `signum` (número de senyal), `act` (nova configuració), `oldact` (configuració antiga o `NULL`).
- **Retorn**: `0` en èxit, `-1` en error.
- **Exemple**:

```c
struct sigaction sa;
sigemptyset(&sa.sa_mask);
sa.sa_flags = 0;
sa.sa_handler = el_meu_handler;
sigaction(SIGINT, &sa, NULL);
```

#### 5. `sigprocmask()`

- **Prototip**: `int sigprocmask(int how, const sigset_t *set, sigset_t *oldset);`
- **Paràmetres**: `how` (`SIG_BLOCK`, `SIG_UNBLOCK`, `SIG_SETMASK`), `set` (conjunt a aplicar), `oldset` (màscara prèvia o `NULL`).
- **Retorn**: `0` en èxit, `-1` en error.
- **Exemple**:

```c
sigset_t mask;
sigemptyset(&mask);
sigaddset(&mask, SIGINT);
sigprocmask(SIG_BLOCK, &mask, NULL); // Bloquejar SIGINT
```

#### 6. `sigsuspend()`

- **Prototip**: `int sigsuspend(const sigset_t *mask);`
- **Paràmetres**: `mask` (màscara temporal durant l'espera).
- **Retorn**: Sempre retorna `**-1**` (`errno = EINTR`) quan es desperta després d'executar el handler.
- **Exemple**:

```c
sigset_t mask_suspend;
sigfillset(&mask_suspend);
sigdelset(&mask_suspend, SIGUSR1); // Desbloquejar només SIGUSR1
sigsuspend(&mask_suspend);
```

#### 7. `open()`

- **Prototip**: `int open(const char *pathname, int flags, mode_t mode);`
- **Paràmetres**: `pathname` (ruta), `flags` (`O_RDONLY`, `O_WRONLY`, `O_RDWR`, `O_CREAT`, `O_TRUNC`, `O_APPEND`), `mode` (permisos si es crea, ex: `0666`).
- **Retorn**: Descriptor de fitxer (`fd >= 0`) o `-1` en error.
- **Exemple**:

```c
int fd = open("fitxer.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666);
if (fd < 0) { perror("Error en open"); exit(1); }
```

#### 8. `read()` i `write()`

- **Prototips**:
    - `ssize_t read(int fd, void *buf, size_t count);`
    - `ssize_t write(int fd, const void *buf, size_t count);`
- **Paràmetres**: `fd` (descriptor TC), `buf` (punter a la memòria), `count` (bytes a transferir).
- **Retorn**: Bytes realment transferits. `read` retorna `0` en EOF. Retornen `-1` en error.
- **Exemple**:

```c
char buffer[256];
ssize_t n = read(0, buffer, sizeof(buffer));
if (n > 0) write(1, buffer, n);
```

#### 9. `lseek()`

- **Prototip**: `off_t lseek(int fd, off_t offset, int whence);`
- **Paràmetres**: `fd` (descriptor TC), `offset` (desplaçament en bytes), `whence` (`SEEK_SET` des de l'inici, `SEEK_CUR` des de la posició actual, `SEEK_END` des del final).
- **Retorn**: Nova posició absoluta en bytes des de l'inici del fitxer, o `(off_t)-1` en error.
- **Exemple**:

```c
off_t mida = lseek(fd, 0, SEEK_END); // Obtenir mida del fitxer
lseek(fd, 0, SEEK_SET);              // Tornar a l'inici
```

#### 10. `dup2()`

- **Prototip**: `int dup2(int oldfd, int newfd);`
- **Paràmetres**: `oldfd` (descriptor existent), `newfd` (descriptor destí sobre el qual es duplica).
- **Retorn**: El valor de `newfd` o `-1` en error.
- **Mecanisme**: Tanca `newfd` si estava obert, fa que `newfd` apunti a la mateixa entrada de la TFO que `oldfd` i incrementa `refs` a la TFO.
- **Exemple**:

```c
int fd = open("log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
dup2(fd, 1); // Redirigir la sortida estàndard (1) a log.txt
close(fd);   // Tancar descriptor duplicat
```

#### 11. `pipe()`

- **Prototip**: `int pipe(int pipefd[2]);`
- **Paràmetres**: `pipefd` (vector de 2 enters: `pipefd[0]` lectura, `pipefd[1]` escriptura).
- **Retorn**: `0` en èxit, `-1` en error.
- **Exemple**:

```c
int pipefd[2];
if (pipe(pipefd) < 0) { perror("Error en pipe"); exit(1); }
```

#### 12. `mkfifo()`

- **Prototip**: `int mkfifo(const char *pathname, mode_t mode);`
- **Paràmetres**: `pathname` (ruta del fitxer FIFO al VFS), `mode` (permisos POSIX, ex: `0666`).
- **Retorn**: `0` en èxit, `-1` en error.
- **Exemple**:

```c
if (mkfifo("la_meva_fifo", 0666) < 0 && errno != EEXIST) {
    perror("Error en mkfifo");
    exit(1);
}
```

#### 13. `sbrk()`

- **Prototip**: `void *sbrk(intptr_t increment);`
- **Paràmetres**: `increment` (nombre de bytes a afegir/treure del _heap_).
- **Retorn**: Adreça de la frontera del _heap_ (_program break_) **anterior** a la modificació, o `(void *)-1` en error.
- **Exemple**:

```c
void *old_break = sbrk(4096); // Augmentar el heap en 1 pàgina (4 KB)
if (old_break == (void *)-1) { perror("Error en sbrk"); exit(1); }
```

#### 14. `mmap()` i `munmap()`

- **Prototips**:
    - `void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);`
    - `int munmap(void *addr, size_t length);`
- **Paràmetres**: `addr` (`NULL`), `length` (mida en bytes), `prot` (`PROT_READ | PROT_WRITE`), `flags` (`MAP_ANONYMOUS | MAP_SHARED` o `MAP_PRIVATE`), `fd` (`-1` si anònim), `offset` (`0`).
- **Retorn**: Punter a la nova regió de memòria o `MAP_FAILED` (`(void *)-1`) en error.
- **Exemple**:

```c
int *mem = mmap(NULL, 1024, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_SHARED, -1, 0);
if (mem == MAP_FAILED) { perror("Error en mmap"); exit(1); }
// Ús de la memòria compartida...
munmap(mem, 1024);
```