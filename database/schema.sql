PRAGMA foreign_keys = ON;

BEGIN TRANSACTION;

CREATE TABLE IF NOT EXISTS platforms (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL UNIQUE,
    extension TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS games (
    id INTEGER PRIMARY KEY,
    title TEXT NOT NULL,
    filepath TEXT NOT NULL UNIQUE,
    platform_id INTEGER NOT NULL,
    available INTEGER NOT NULL DEFAULT 1
        CHECK (available IN (0, 1)),
    added_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (platform_id)
        REFERENCES platforms(id)
        ON DELETE RESTRICT
);

CREATE TABLE IF NOT EXISTS profiles (
    id INTEGER PRIMARY KEY,
    username TEXT NOT NULL UNIQUE,
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS sessions (
    id INTEGER PRIMARY KEY,
    game_id INTEGER NOT NULL,
    profile_id INTEGER NOT NULL,
    started_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    ended_at TEXT,
    duration_seconds INTEGER NOT NULL DEFAULT 0
        CHECK (duration_seconds >= 0),

    FOREIGN KEY (game_id)
        REFERENCES games(id)
        ON DELETE RESTRICT,

    FOREIGN KEY (profile_id)
        REFERENCES profiles(id)
        ON DELETE RESTRICT
);

CREATE TABLE IF NOT EXISTS favorites (
    profile_id INTEGER NOT NULL,
    game_id INTEGER NOT NULL,
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,

    PRIMARY KEY (profile_id, game_id),

    FOREIGN KEY (profile_id)
        REFERENCES profiles(id)
        ON DELETE CASCADE,

    FOREIGN KEY (game_id)
        REFERENCES games(id)
        ON DELETE CASCADE
);

CREATE INDEX IF NOT EXISTS idx_sessions_profile_game
    ON sessions(profile_id, game_id);

CREATE INDEX IF NOT EXISTS idx_games_platform
    ON games(platform_id);

INSERT INTO platforms (name, extension)
VALUES
    ('Game Boy', '.gb'),
    ('Game Boy Color', '.gbc'),
    ('Game Boy Advance', '.gba'),
    ('Nintendo Entertainment System', '.nes'),
    ('Super Nintendo', '.snes'),
    ('Super Nintendo SFC', '.sfc')
ON CONFLICT DO NOTHING;

INSERT INTO profiles (username)
VALUES ('Marcel'), ('Marco')
ON CONFLICT DO NOTHING;

COMMIT;
