-- Migration: 0084_bot_text_tavern_line
-- Date:    2026-11-29
-- Purpose: Karrz1/ForeverCore 0.1.40 reworded one guild tavern line in its 0067_bot_text_pools ("more bots should hit the
--          tavern" -> "more people should hit the tavern": a bot does not talk about bots). Everlake already has that migration
--          as 9003 with the old line, so this changes the one row. The builtin pool in GuildRules.cpp has the new line too.
-- Reverts: yes (the same UPDATE the other way).
--
-- @target: shared

UPDATE IGNORE {SHARED}.playerbot_v2_bot_text SET text = 'more people should hit the tavern'
    WHERE name = 'guild_tavern_chat' AND text = 'more bots should hit the tavern';

INSERT INTO {SHARED}.playerbot_v2_schema_version (version, sha256) VALUES
    (84, REPEAT('0', 64))
ON DUPLICATE KEY UPDATE applied_at = CURRENT_TIMESTAMP;
