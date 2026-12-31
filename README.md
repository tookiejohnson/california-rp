## How to Run the Server

**Requirements:**
- `MySQL 8.4 TLS`

### Windows

1. Import `server.sql` into your database.
2. Install the [open.mp Launcher](https://github.com/openmultiplayer/launcher/releases/download/v1.8.0/omp-launcher-setup.exe).
3. Download the server `.zip` archive and extract it to a directory of your choice.

   [Download Server Archive](https://github.com/tookiejohnson/california-rp/archive/refs/heads/dev.zip)

4. Compile `main.pwn`.
5. Add the following environment variables containing your database credentials:
   - `DB_HOST`
   - `DB_USER`
   - `DB_PASSWORD`
   - `DB_DATABASE`
6. Run `omp-server.exe`.
7. Enjoy the game by connecting to `localhost:7777`.

## Как запустить сервер

**Требования:**
- `MySQL 8.4 TLS`

### Windows

1. Импортировать `server.sql` в базу данных.
2. Установить [лаунчер open.mp](https://github.com/openmultiplayer/launcher/releases/download/v1.8.0/omp-launcher-setup.exe)
3. Скачать `.zip` архив сервера и распаковать в удобном для вас месте.

    [Скачать архив](https://github.com/tookiejohnson/california-rp/archive/refs/heads/dev.zip)

4. Скомпилировать `main.pwn`.
5. Добавить в ваше окружение переменные, содержащие данные о вашей базе данных:
    - `DB_HOST`
    - `DB_USER`
    - `DB_PASSWORD`
    - `DB_DATABASE`
6. Запустить `omp-server.exe`.
7. Можете наслаждаться игрой по следующему IP: `localhost:7777`.