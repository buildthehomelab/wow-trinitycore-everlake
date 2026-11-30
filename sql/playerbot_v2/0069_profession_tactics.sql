-- Migration: 0069_profession_tactics
-- Date:    2026-11-29
-- Purpose: Hand overrides for how the bots level their crafting professions, kept in the shared DB so they can be changed
--          without a rebuild (`.playerbot reload` reads them). Bot/Profession/ProfessionTactics.h works the plan out from the
--          realm's own data (the recipes a bot knows and their skill colours, the reagents vendors sell, the trainers and what
--          they teach), so no row is needed for a bot to level: these rows only steer it.
--
--          playerbot_v2_profession_tactic
--            skill_line  the profession (164 Blacksmithing, 165 Leatherworking, 171 Alchemy, 197 Tailoring, 202 Engineering,
--                        333 Enchanting, 185 Cooking, 129 First Aid)
--            kind        what the row says:
--                          prefer  spell `value` is the recipe to craft for skill while the skill is in [from_skill, to_skill),
--                                  when the bot knows it and it is not gray
--                          avoid   spell `value` is never crafted for skill
--            from_skill to_skill   the band of a prefer row (0 for avoid)
--            value       the recipe's spell id
--            enabled     0 = leave the row out without deleting it
--            comment     for people reading the table
--
--          Rows here: the two Alchemy transmutes the PTR trainers teach at 225 (a day's cooldown and costly bars): never crafted
--          for skill.
-- Reverts: yes (DROP TABLE {SHARED}.playerbot_v2_profession_tactic).

-- @target: shared

CREATE TABLE IF NOT EXISTS {SHARED}.playerbot_v2_profession_tactic (
    id         INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    skill_line SMALLINT UNSIGNED NOT NULL,
    kind       VARCHAR(16)       NOT NULL,
    from_skill SMALLINT UNSIGNED NOT NULL DEFAULT 0,
    to_skill   SMALLINT UNSIGNED NOT NULL DEFAULT 0,
    value      INT UNSIGNED      NOT NULL DEFAULT 0,
    enabled    TINYINT UNSIGNED  NOT NULL DEFAULT 1,
    comment    VARCHAR(255)      NOT NULL DEFAULT '',
    PRIMARY KEY (id),
    UNIQUE KEY uq_skill_kind_value_band (skill_line, kind, value, from_skill)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO {SHARED}.playerbot_v2_profession_tactic (skill_line, kind, from_skill, to_skill, value, comment) VALUES
(171, 'avoid', 0, 0, 11480, 'Transmute: Mithril to Truesilver: a cooldown and a Mithril Bar a craft, not a skill-up recipe'),
(171, 'avoid', 0, 0, 11479, 'Transmute: Iron to Gold: a cooldown and an Iron Bar a craft, not a skill-up recipe');
