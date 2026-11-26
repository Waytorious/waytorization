# Практическая работа № 5 (Вариант 9)

**Тема:** Особенности использования систем контроля версий (`Git` и глобальные репозитории на примере `GitHub`)

---

## Часть I. Работа с локальным репозиторием Git

### 1. Инициализация репозитория и первый коммит
За основу взята программа из практической работы № 3 (`main.c`, `first.c`, `second.c`, `fun.h`, `Makefile`, `build.bat`) и добавлен файл [.gitignore](file:///Users/waytorious/Desktop/comp_practice/practice%205/.gitignore).

```bash
git init -b main
git config user.name "Waytorious"
git config user.email "waytoriousgamer@gmail.com"
git add .
git commit -m "Initial commit: cross-platform Lab 3 program (Variant 9)"
```

### 2. Создание двух ветвей (`no-windows` и `no-linux`)
- **Ветвь `no-windows` (`e455d21`):** из `main.c` удалена поддержка Windows (`#ifdef _WIN32`, `<windows.h>`, `LoadLibrary`/`GetProcAddress`/`FreeLibrary`), удалён `build.bat` (`git rm build.bat`).
- **Ветвь `no-linux` (`d43d43a`):** из `main.c` удалена поддержка Linux/macOS (`<dlfcn.h>`, `dlopen`/`dlsym`/`dlclose`, `#ifdef __APPLE__`), удалён `Makefile` (`git rm Makefile`).

```bash
git checkout -b no-windows
git rm build.bat
# редактирование main.c (оставлена только реализация для Linux/macOS)
git add main.c
git commit -m "Remove Windows support (keep Linux/macOS dlopen only)"

git checkout main
git checkout -b no-linux
git rm Makefile
# редактирование main.c (оставлена только реализация для Windows)
git add main.c
git commit -m "Remove Linux support (keep Windows LoadLibrary only)"
```

### 3. Сравнение ветвей и выявление конфликтов
Сравнение ветвей выполняется командой `git diff no-windows no-linux`:
- `Makefile` — удалён в `no-linux`;
- `build.bat` — отсутствует в `no-windows`, присутствует в `no-linux`;
- `main.c` — различаются подключаемые заголовки (`<dlfcn.h>` vs `<windows.h>`), макросы `LIB1`/`LIB2` и функция `LoadRun` (`dlopen`/`dlsym`/`dlclose` vs `LoadLibrary`/`GetProcAddress`/`FreeLibrary`).

При попытке слияния (`git checkout no-windows && git merge no-linux`) возникает конфликт содержимого в `main.c`:
```text
Auto-merging main.c
CONFLICT (content): Merge conflict in main.c
Automatic merge failed; fix conflicts and then commit the result.
```

Фрагмент файла `main.c` с маркерами конфликта:
```c
<<<<<<< HEAD
#include <dlfcn.h>
...
void LoadRun(const char *s) {
    void *lib = dlopen(s, RTLD_LAZY);
=======
#include <windows.h>
...
void LoadRun(const char *s) {
    void *lib = LoadLibrary(s);
>>>>>>> no-linux
```

Отмена незавершённого слияния:
```bash
git merge --abort
```

### 4. Просмотр истории изменений и восстановление исходной версии
```bash
git log --all --graph --oneline --decorate
```
Граф коммитов на этапе слияния:
```text
* d43d43a (no-linux) Remove Linux support (keep Windows LoadLibrary only)
| * e455d21 (no-windows) Remove Windows support (keep Linux/macOS dlopen only)
|/  
* f377679 (HEAD -> main) Initial commit: cross-platform Lab 3 program (Variant 9)
```

Переключение обратно на `main` полностью восстанавливает исходную кроссплатформенную версию программы (`diff` с файлами из `practice 3/` не даёт расхождений):
```bash
git checkout main
```

### 5. Основные команды Git
- `git status` — состояние рабочей директории и индекса.
- `git add <file>` — добавление изменений в индекс (staging area).
- `git commit -m "<msg>"` — фиксация слепка из индекса в истории репозитория.
- `git diff` — сравнение рабочей директории, индекса, коммитов или ветвей.
- `git branch` — просмотр, создание и удаление ветвей.
- `git checkout <branch/commit>` — переключение ветвей или восстановление файлов.
- `git merge <branch>` — слияние указанной ветви в текущую.
- `git log` — просмотр истории коммитов.
- `git reset` — перемещение указателя `HEAD` и/или сброс индекса и рабочей директории.
- `git rm` / `git mv` — удаление / перемещение отслеживаемых файлов.
- `git clean` — удаление неотслеживаемых файлов.
- `git stash` — временное сохранение незакоммиченных изменений.
- `git fetch` / `git pull` / `git push` — обмен изменениями с удалённым репозиторием.

---

## Часть II. Сравнение СКВ и работа с глобальным репозиторием (GitHub)

### 1. Сравнение систем контроля версий (CVS, SVN, Git)

| Критерий | CVS | SVN (Subversion) | Git |
| :--- | :--- | :--- | :--- |
| **Архитектура** | Централизованная (клиент–сервер) | Централизованная (клиент–сервер) | Распределённая (полная копия у каждого клиента) |
| **Хранение данных** | Наборы изменений (дельты) по каждому файлу отдельно | Дельты по ревизиям всего дерева каталогов | Слепки состояния (snapshots) всего проекта |
| **Нумерация версий** | Отдельная версия для каждого файла (`1.1`, `1.2`…) | Единый монотонный номер ревизии (`r1`, `r2`…) | SHA-1 / SHA-256 хеш коммита |
| **Атомарность коммитов** | Нет (файлы коммитятся по отдельности) | Да (коммит охватывает все изменённые файлы) | Да |
| **Ветвление и слияние** | Медленное (теги/ветки создаются на сервере, копируя историю) | Реализуется копированием каталогов (`branches/`, `tags/`), требует доступа к серверу | Быстрое и локальное (ветка — лёгкий указатель на коммит) |
| **Работа без сети** | Ограничена (коммиты, лог и ветвление требуют сервер) | Ограничена (коммиты, лог и ветвление требуют сервер) | Полноценная (весь репозиторий и история локальны) |

### 2. Обзор глобальных репозиториев для Git
- **GitHub** — крупнейшая платформа хостинга Git-репозиториев с поддержкой Pull Requests, Issues, GitHub Actions (CI/CD), GitHub Pages и CLI (`gh`).
- **GitLab** — платформа с акцентом на полный DevOps-цикл (встроенный CI/CD, Container Registry, возможность self-hosted установки).
- **Bitbucket** — Git-хостинг от Atlassian с тесной интеграцией с Jira и Trello.
- **GitFlic / Codeberg** — альтернативные облачные Git-платформы для хостинга открытых и приватных проектов.

### 3. Регистрация и работа с GitHub
1. **Регистрация:** открыть `https://github.com`, нажать *Sign up*, указать email, пароль, имя пользователя (например, `Waytorious`) и подтвердить учётную запись.
2. **Создание удалённого репозитория:** нажать `+` → *New repository*, задать имя репозитория, выбрать видимость (*Public* / *Private*) и нажать *Create repository*.
3. **Настройка аутентификации:** добавить SSH-ключ (`~/.ssh/id_ed25519.pub`) в *Settings → SSH and GPG keys* или авторизоваться через GitHub CLI (`gh auth login`).
4. **Привязка локального репозитория и отправка изменений в `Waytorious/waytorization`:**
   ```bash
   git remote add origin https://github.com/Waytorious/waytorization.git
   git push --force-with-lease -u origin main
   git push -u origin no-windows no-linux
   ```
   Привязанный удалённый репозиторий: `https://github.com/Waytorious/waytorization`.
5. **Дальнейшая работа:** получение обновлений через `git fetch` / `git pull`, отправка новых коммитов и веток через `git push`, просмотр коммитов, веток и Pull Requests в веб-интерфейсе GitHub.

---

## Ответы на контрольные вопросы (к защите)

1. **Что такое система контроля версий?**  
   Программный инструмент, отслеживающий изменения в файлах проекта во времени, позволяющий возвращаться к прошлым версиям, сравнивать правки и организовывать совместную работу разработчиков.

2. **Что представляет собой репозиторий в СКВ и что конкретно он хранит?**  
   Хранилище (база данных) проекта (в Git — скрытый каталог `.git/`), которое содержит полную историю коммитов, деревья файлов, содержимое версий (blobs), указатели веток и тегов, а также конфигурацию и связи с удалёнными репозиториями.

3. **Что такое ветви версий в репозитории, что происходит при слиянии ветвей и что такое конфликты ветвей?**  
   Ветвь — независимая линия разработки (в Git — указатель на коммит). При слиянии (`git merge`) изменения из одной ветви объединяются с другой относительно их общего предка. Конфликт возникает, если в обеих ветвях изменены одни и те же строки файла (или файл удалён в одной ветви и изменён в другой) и Git не может объединить их автоматически.

4. **Основные команды Git:**  
   `git init`, `git clone`, `git status`, `git add`, `git commit`, `git diff`, `git branch`, `git checkout` / `git switch`, `git merge`, `git log`, `git reset`, `git stash`, `git fetch`, `git pull`, `git push`.

5. **Основные команды SVN:**  
   `svn checkout` (выгрузка рабочей копии), `svn update` (обновление до последней ревизии), `svn add` / `svn delete`, `svn status`, `svn diff`, `svn commit` (отправка изменений на сервер), `svn log`, `svn copy` (создание ветки/тега), `svn merge`, `svn revert`.

6. **Различия Git и SVN:**  
   SVN — централизованная СКВ (история хранится на сервере, коммиты и ветвление требуют связи с сервером, версии нумеруются последовательно `r1, r2...`, ветки — копии директорий). Git — распределённая СКВ (полная история хранится локально, работа и ветвление выполняются автономно и мгновенно, коммиты идентифицируются криптографическими хешами).
