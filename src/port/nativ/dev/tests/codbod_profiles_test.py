"""Exercise portable CoD-BOD profiles through the shipped command line."""

import hashlib
import json
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
import warnings
import zipfile


PIPELINE = Path(__file__).resolve().parents[2] / 'pipeline/codbod_profiles.py'
TROPHY = Path('fs/ux0/user/00/trophy/data/NPWR03875_00/nativ_trophies.txt')


def save(version, marker):
    data = bytearray(65536)
    struct.pack_into('<4I', data, 0, version, 48 if marker else 16, 1, int(bool(marker)))
    if marker:
        struct.pack_into('<I20sII', data, 16, 0, b'Example', 48, 0)
        data[-1] = marker
    return bytes(data)


class ProfileCLI(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        # app0.link records the resolved path, including the expanded Windows user directory.
        self.directory = Path(temporary.name).resolve(strict=True)
        self.store = self.directory / 'profiles'
        self.baseline = self.directory / 'baseline'
        self.game = self.directory / 'game data'
        self.game.mkdir()
        (self.baseline / 'fs').mkdir(parents=True)
        (self.baseline / 'fs/app0.link').write_text('../../game data\n', encoding='utf-8')
        (self.baseline / 'launcher').mkdir()
        (self.baseline / 'settings.ini').write_text(
            'online = 1\nrender_scale = 3\nbind_square = Mouse 4\ncodbod_hud_ammo_scale = 73\n'
            'np_account_id = not-portable\nopen_psid = not-portable\nnet_redirect = C:\\private\n'
            'codbod_cheat_ammo = 1\n', encoding='utf-8')
        (self.baseline / 'launcher/settings.ini').write_text('osd = 1\nprivate_server = 192.0.2.1\n', encoding='utf-8')
        original_save = self.baseline / 'fs/savedata0'
        original_save.mkdir()
        (original_save / 'profile.dat').write_bytes(save(10, 1))
        (original_save / 'level.dat').write_bytes(save(10, 0))
        (original_save / '.slot0').write_bytes(bytes(844))
        (self.baseline / TROPHY).parent.mkdir(parents=True)
        (self.baseline / TROPHY).write_bytes(b'1 63931183200000000\n')

    def run_cli(self, *args, passes=True):
        response = subprocess.run([sys.executable, '-I', PIPELINE, *args],
                                  capture_output=True, encoding='utf-8', timeout=20)
        self.assertEqual(response.returncode == 0, passes, response.stderr)
        if passes:
            return response.stdout.strip()
        return response

    def test_create_new_profile_without_old_progress(self):
        selected = self.run_cli('create', self.store, self.baseline, '  Алекс Mason  ')
        self.assertRegex(selected, r'^[0-9a-f]{32}$')
        profile = self.store / selected
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), selected)
        self.assertEqual((profile / 'profile-name.txt').read_text(encoding='utf-8').strip(), 'Алекс Mason')
        self.assertEqual(Path((profile / 'fs/app0.link').read_text(encoding='utf-8').strip()), self.game)
        self.assertFalse((profile / 'fs/savedata0').exists())
        self.assertFalse((profile / TROPHY).exists())
        config = (profile / 'settings.ini').read_text(encoding='utf-8')
        self.assertEqual(config, 'input_mode = kbm\nonline = 0\nonline_overlay = 0\n')
        self.assertEqual((profile / 'launcher/settings.ini').read_text(encoding='utf-8'),
                         'online = 0\nonline_overlay = 0\n')
        self.assertFalse(any(profile.glob('settings.ini.*.ini')))

    def test_export_import_are_portable_and_preserve_guest_bytes(self):
        archive = self.directory / 'test.zip'
        self.run_cli('export', self.baseline, archive)
        with zipfile.ZipFile(archive) as bundle:
            names = set(bundle.namelist())
            self.assertIn('manifest.json', names)
            self.assertNotIn('fs/app0.link', names)
            self.assertFalse(any(b'not-portable' in bundle.read(name) for name in names))
        identifier = self.run_cli('import', self.store, self.baseline, archive)
        imported = self.store / identifier
        self.assertEqual((imported / 'profile-name.txt').read_text(encoding='utf-8').strip(), 'Default (2)')
        for member in ('fs/savedata0/profile.dat', 'fs/savedata0/level.dat', 'fs/savedata0/.slot0', TROPHY):
            self.assertEqual((imported / member).read_bytes(), (self.baseline / member).read_bytes())
        (imported / 'fs/savedata0/profile.dat').write_bytes(save(10, 2))
        self.assertEqual((self.baseline / 'fs/savedata0/profile.dat').read_bytes(), save(10, 1))
        self.assertEqual(self.run_cli('activate', self.store, 'default'), 'default')
        self.assertEqual(self.run_cli('activate', self.store, identifier), identifier)

    def test_round_trip_preserves_menu_settings_and_all_preset_slots(self):
        game_config = {
            'codbod_hud_grenade_throwback_scale': '73', 'codbod_hud_streak_button_x': '-4.25',
            'codbod_qol_weapon': '1', 'codbod_frame_rate': '60', 'codbod_fov_degrees': '103.4',
            'codbod_mouse_aim_button': 'right', 'codbod_menu_cursor': '1', 'codbod_display_gamma': '1.1',
            'stick_deadzone': '.18', 'mouse_deadzone': '0', 'bind_square': 'Keypad /', 'bind_up': '\\',
            'bind_down': 'Keypad = (AS400)', 'bind_left': 'Keypad +/-', 'bind_right': 'Clear / Again',
            'padbind_cross': 'south', 'controller_layout': '2', 'game_language': 'russian',
            'codbod_profile_avatar': '9', 'codbod_profile_avatar_tone': '3', 'launcher_language': 'en',
            'codbod_gamepad_rumble': '0', 'codbod_gamepad_rumble_strength': '93', 'codbod_gamepad_look_x': '2.5',
            'codbod_gamepad_look_y': '0.5', 'codbod_cheat_ammo': '1', 'codbod_cheat_quiet_enemies': '1', 'codbod_cheat_tutorial': '1',
            'padbind_cascade_custom_lxneg': 'rawaxis14-', 'bind_cascade_knife': '/',
        }
        shared_config = {
            'render_scale': '3', 'aspect': 'fill', 'aspect_ratio': '21:9', 'hud_layout': '16:9',
            'vsync': 'on', 'anisotropy': '16', 'osd': '2', 'shadow_filter': '2', 'ssao_strength': '1.25',
            'post_aa': '1', 'fsr': '1', 'gyro_pose': 'upright', 'volume': '.25',
            'touch_cursor_draw_directions': '16', 'touch_twist_speed': '1', 'frames_in_flight': '2',
        }
        preset_config = {
            **{f'settings.ini.hud-{slot}.ini': {'codbod_hud_grenade_throwback_scale': str(70 + slot)}
               for slot in range(1, 7)},
            **{f'settings.ini.image-{slot}.ini': {'codbod_display_gamma': f'1.{slot}'}
               for slot in range(1, 6)},
        }
        payload = {'settings.ini': game_config, 'launcher/settings.ini': shared_config, **preset_config}
        for path, rows in payload.items():
            (self.baseline / path).write_text(''.join(f'{key} = {value}\n' for key, value in rows.items()),
                                               encoding='utf-8')
        archive = self.directory / 'presets.zip'
        self.run_cli('export', self.baseline, archive)
        result = self.run_cli('import', self.store, self.baseline, archive)
        for path, rows in payload.items():
            restored = (self.store / result / path).read_text(encoding='utf-8')
            output = dict(line.split(' = ', 1) for line in restored.splitlines())
            self.assertEqual({key: output.get(key) for key in rows}, rows)

    def test_two_digit_avatar_archive(self):
        for number in ('10', '11', '12', '19', '20', '28'):
            with self.subTest(avatar=number):
                config = f'codbod_profile_avatar = {number}\ncodbod_profile_avatar_tone = 1\n'
                (self.baseline / 'settings.ini').write_text(config, encoding='utf-8')
                archive = self.directory / f'avatar-{number}.zip'
                self.run_cli('export', self.baseline, archive)
                restored = self.run_cli('import', self.store, self.baseline, archive)
                lines = (self.store / restored / 'settings.ini').read_text(encoding='utf-8').splitlines()
                for line in config.splitlines():
                    self.assertIn(line, lines)

    def test_duplicate_names_create_distinct_profiles(self):
        first = self.run_cli('create', self.store, self.baseline, 'Игрок')
        second = self.run_cli('create', self.store, self.baseline, 'игрок')
        self.assertNotEqual(first, second)
        self.assertEqual((self.store / second / 'profile-name.txt').read_text(encoding='utf-8').strip(), 'игрок (2)')
        archive = self.directory / 'test.zip'
        self.run_cli('export', self.store / first, archive)
        third = self.run_cli('import', self.store, self.baseline, archive)
        self.assertEqual((self.store / third / 'profile-name.txt').read_text(encoding='utf-8').strip(), 'Игрок (3)')

    def test_cascade_nickname_and_named_grade_round_trip(self):
        source = self.run_cli('create', self.store, self.baseline, '?Woods2026!')
        root = self.store / source
        requested = {'codbod_grade_name_1': 'Ночная операция', 'codbod_grade_1_7': '-15',
                     'codbod_grade_active': '1', 'codbod_osd_size': '125', 'codbod_osd_x': '4500', 'codbod_osd_y': '10000',
                     'codbod_audio_voice': '32', 'codbod_audio_music': '77', 'codbod_audio_effects': '94'}
        config = ''.join(f'{key} = {value}\n' for key, value in requested.items())
        (root / 'settings.ini').write_text(config + 'codbod_grade_name_2 = ' + 'x'*65 + '\n', encoding='utf-8')
        archive = self.directory / 'cascade.zip'
        self.run_cli('export', root, archive)
        imported = self.store / self.run_cli('import', self.store, self.baseline, archive)
        self.assertEqual((imported / 'profile-name.txt').read_text(encoding='utf-8').strip(), '?Woods2026! (2)')
        saved = dict(line.split(' = ', 1) for line in (imported / 'settings.ini').read_text(encoding='utf-8').splitlines())
        self.assertEqual({key: saved[key] for key in requested}, requested)
        self.assertNotIn('codbod_grade_name_2', saved)

    def test_launch_events_mixed_with_legacy_durations_and_unfinished_launches(self):
        module = runpy.run_path(str(PIPELINE))
        journal = 'playtime-sessions.txt'
        (self.baseline / journal).write_bytes(b'120\n43')
        module['record_launch'](self.baseline, 1700000000)
        module['record_playtime'](self.baseline, 35)
        module['record_launch'](self.baseline, 1700001000)
        expected = b'120\n43\n@1700000000\n35\n@1700001000\n'
        self.assertEqual((self.baseline / journal).read_bytes(), expected)
        archive = self.directory / 'launches.zip'
        self.run_cli('export', self.baseline, archive)
        identifier = self.run_cli('import', self.store, self.baseline, archive)
        self.assertEqual((self.store / identifier / journal).read_bytes(), expected)
        for invalid in [b'@0', b'@', b'@-1', b'@1.2', b'@001', b'@10000000000']:
            with self.assertRaises(ValueError):
                module['validate_progress']({journal: invalid})

    def test_combat_events_preserved_on_migration_and_backed_up_before_reset(self):
        combat = 'fs/reclassified-combat.log'
        events = bytes(range(256)) * 20
        (self.baseline / combat).write_bytes(events)
        archive = self.directory / 'combat.zip'
        self.run_cli('export', self.baseline, archive)
        identifier = self.run_cli('import', self.store, self.baseline, archive)
        recovered = self.store / identifier
        self.assertEqual((recovered / combat).read_bytes(), events)
        self.run_cli('reset', self.store, self.baseline, identifier)
        self.assertFalse((recovered / combat).exists())
        backup, = recovered.glob('.progress-backup-*')
        self.assertEqual((backup / combat).read_bytes(), events)
        self.assertEqual((self.baseline / combat).read_bytes(), events)
        with (self.baseline / combat).open('wb') as stream:
            stream.truncate(8 * 1024 * 1024 + 1)
        self.run_cli('export', self.baseline, self.directory / 'oversize.zip', passes=False)

    def test_confirmed_eliminations_compact_across_migrations_and_reset(self):
        total, log = 'fs/reclassified-kills.txt', 'fs/reclassified-kills.log'
        (self.baseline / total).write_bytes(b'42\n')
        (self.baseline / log).write_bytes(b'KKK')
        archive = self.directory / 'counts.zip'
        self.run_cli('export', self.baseline, archive)
        with zipfile.ZipFile(archive) as bundle:
            self.assertEqual(bundle.read(total), b'45\n')
            self.assertNotIn(log, bundle.namelist())
        identifier = self.run_cli('import', self.store, self.baseline, archive)
        recovered = self.store / identifier
        self.assertEqual((recovered / total).read_bytes(), b'45\n')
        (recovered / log).write_bytes(b'K')
        self.run_cli('reset', self.store, self.baseline, identifier)
        self.assertFalse((recovered / total).exists())
        self.assertFalse((recovered / log).exists())
        self.assertEqual((self.baseline / log).read_bytes(), b'KKK')

    def test_dashboard_renames_resets_and_moves_only_the_selected_profile(self):
        sessions = 'playtime-sessions.txt'
        (self.baseline / sessions).write_bytes(b'3600\n48720\n')
        archive = self.directory / 'clock.zip'
        self.run_cli('export', self.baseline, archive)
        first = self.run_cli('import', self.store, self.baseline, archive)
        second = self.run_cli('create', self.store, self.baseline, 'Other')
        selected = self.store / first
        self.run_cli('rename', self.store, self.baseline, first, 'Другой')
        self.assertEqual((selected / 'profile-name.txt').read_text(encoding='utf-8').strip(), 'Другой')
        self.run_cli('rename', self.store, self.baseline, first, 'other', passes=False)
        self.run_cli('reset', self.store, self.baseline, '../baseline', passes=False)
        self.assertEqual((selected / sessions).read_bytes(), b'3600\n48720\n')
        before_settings = (selected / 'settings.ini').read_bytes()
        self.run_cli('reset', self.store, self.baseline, first)
        self.assertFalse((selected / sessions).exists())
        self.assertFalse((selected / TROPHY).exists())
        self.assertFalse((selected / 'fs/savedata0/profile.dat').exists())
        self.assertEqual((selected / 'settings.ini').read_bytes(), before_settings)
        backup, = selected.glob('.progress-backup-*')
        self.assertEqual((backup / sessions).read_bytes(), b'3600\n48720\n')
        self.assertEqual((backup / 'fs/savedata0/profile.dat').read_bytes(), save(10, 1))
        self.assertTrue((self.baseline / TROPHY).is_file())
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), second)
        self.run_cli('activate', self.store, first)
        self.run_cli('delete', self.store, self.baseline, first)
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), 'default')
        self.assertFalse(selected.exists())
        self.assertFalse(any(self.store.glob('.deleting-profile-*')))
        self.assertTrue((self.store / second).is_dir())

    def test_retire_the_default_after_creation_then_protect_the_last_profile(self):
        self.run_cli('delete', self.store, self.baseline, 'default', passes=False)
        self.assertTrue((self.baseline / 'settings.ini').is_file())
        archive = self.directory / 'before-delete.zip'
        self.run_cli('export', self.baseline, archive)
        identifier = self.run_cli('create', self.store, self.baseline, 'Remaining')
        self.run_cli('activate', self.store, 'default')
        installation = self.baseline / 'launcher' / 'cascade-storage.ini'
        installation.write_text('fixture', encoding='utf-8')
        self.run_cli('delete', self.store, self.baseline, 'default')
        self.assertTrue((self.store / 'default-deleted').is_file())
        self.assertTrue((self.baseline / 'fs/app0.link').is_file())
        self.assertTrue(installation.is_file())
        self.assertFalse((self.baseline / 'settings.ini').exists())
        self.assertFalse((self.baseline / 'fs/savedata0').exists())
        self.assertFalse((self.baseline / TROPHY).exists())
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), identifier)
        self.run_cli('activate', self.store, 'default', passes=False)
        self.run_cli('delete', self.store, self.baseline, identifier, passes=False)
        reimported = self.run_cli('import', self.store, self.baseline, archive)
        self.assertTrue((self.store / reimported / 'fs/app0.link').is_file())

    def test_delete_rollback_preserves_selection_and_files_until_marker_commit(self):
        identifier = self.run_cli('create', self.store, self.baseline, 'Remaining')
        operation = runpy.run_path(str(PIPELINE))['remove_profile']
        def fail_active(*args):
            raise OSError("fixture failure")

        with patch.dict(operation.__globals__, {'write_active': fail_active}):
            with self.assertRaises(OSError):
                operation(self.store, self.baseline, identifier)
        self.assertTrue((self.store / identifier / 'settings.ini').is_file())
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), identifier)
        self.run_cli('activate', self.store, 'default')
        write_profile_text = operation.__globals__['write_profile_text']

        def fail_default_marker(target, text, encoding="utf-8"):
            if target.name == "default-deleted":
                raise OSError("fixture failure")
            write_profile_text(target, text, encoding)

        with patch.dict(operation.__globals__, {'write_profile_text': fail_default_marker}):
            with self.assertRaises(OSError):
                operation(self.store, self.baseline, 'default')
        self.assertTrue((self.baseline / 'settings.ini').is_file())
        self.assertTrue((self.baseline / TROPHY).is_file())
        self.assertFalse((self.store / 'default-deleted').exists())
        self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), 'default')
        self.assertFalse(any(self.baseline.glob('.deleting-profile-*')))

    def test_archive_round_trips_validated_presets_and_local_cheat_history(self):
        identifier = '65dd8360-c479-46bb-9834-8344303e5b3b'
        hud = {'activePreset': identifier, 'presets': [{'id': identifier, 'name': 'My layout',
                'base': 'modern', 'slotLines': True, 'qol': [False, True, True, False],
                'layers': {'operations': [{'x': 12.5, 'y': 80, 'size': 105, 'visible': True}] * 42}}]}
        hud_data = json.dumps(hud).encode('utf-8')
        (self.baseline / 'hud-presets.json').write_bytes(hud_data)
        cheat = self.baseline / 'fs/.local-cheats/trophies.json'
        cheat.parent.mkdir()
        cheat_data = b'{"added":["1 63931183200000000"]}'
        cheat.write_bytes(cheat_data)
        archive = self.directory / 'portable.zip'
        self.run_cli('export', self.baseline, archive)
        selected = self.store / self.run_cli('import', self.store, self.baseline, archive)
        self.assertEqual((selected / 'hud-presets.json').read_bytes(), hud_data)
        self.assertEqual((selected / 'fs/.local-cheats/trophies.json').read_bytes(), cheat_data)
        self.run_cli('reset', self.store, self.baseline, selected.name)
        self.assertFalse((selected / 'fs/.local-cheats').exists())
        self.assertEqual((selected / 'hud-presets.json').read_bytes(), hud_data)
        cheat.write_bytes(b'{"added":["99 63931183200000000"]}')
        self.run_cli('export', self.baseline, self.directory / 'invalid-cheats.zip', passes=False)
        cheat.write_bytes(cheat_data)
        hud["presets"][0]["layers"]["operations"][0]["size"] = 200
        (self.baseline / 'hud-presets.json').write_text(json.dumps(hud), encoding='utf-8')
        self.run_cli('export', self.baseline, self.directory / 'invalid-hud.zip', passes=False)

    def test_mission_history_may_only_change_the_target_record(self):
        data = bytearray(save(10, 1))
        struct.pack_into('<I', data, 4, 512)
        struct.pack_into('<20sII', data, 20, b'Profile', 64, 256)
        data[64:72] = b'NPR\0\x08\x00\x01\x00'
        (self.baseline / 'fs/savedata0/profile.dat').write_bytes(data)
        cheat = self.baseline / 'fs/.local-cheats/mission-stars.json'
        cheat.parent.mkdir()
        cheat.write_bytes(b'{"fields":[[72,"00000000","04040404"]]}')
        self.run_cli('export', self.baseline, self.directory / 'allowed.zip')
        cheat.write_bytes(b'{"fields":[[68,"08000100","04040404"]]}')
        self.run_cli('export', self.baseline, self.directory / 'rejected.zip', passes=False)

    def test_rejected_archives_leave_active_untouched(self):
        selected = self.run_cli('create', self.store, self.baseline, 'Profile')
        clean = self.directory / 'clean.zip'
        self.run_cli('export', self.baseline, clean)
        with zipfile.ZipFile(clean) as bundle:
            files = [(name, bundle.read(name)) for name in bundle.namelist()]
        cases = {
            'escape': files + [('../settings.ini', b'injected')],
            'duplicate': files + [files[0]],
            'case-collision': files + [('SETTINGS.INI', b'duplicate')],
            'extra': files + [('fs/app0.link', b'C:\\secret')],
            'oversized': [(name, b'x' * 100_000 if name == 'settings.ini' else data) for name, data in files],
            'digest': [(name, b'osd = 0\n' if name == 'settings.ini' else data) for name, data in files],
        }
        for case, rows in cases.items():
            with self.subTest(case=case):
                path = self.directory / (case + '.zip')
                with warnings.catch_warnings(), zipfile.ZipFile(path, 'w') as archive:
                    warnings.simplefilter('ignore', UserWarning)
                    for name, payload in rows:
                        archive.writestr(name, payload)
                self.run_cli('import', self.store, self.baseline, path, passes=False)
                self.assertEqual((self.store / 'active.txt').read_text(encoding='ascii').strip(), selected)
                self.assertCountEqual([p.name for p in self.store.iterdir()], ['active.txt', selected])
        self.assertFalse((self.directory / 'settings.ini').exists())

    def test_export_existing_archive_keeps_existing_bytes(self):
        path = self.directory / 'existing.zip'
        path.write_bytes(b'preserve')
        self.run_cli('export', self.baseline, path, passes=False)
        self.assertEqual(path.read_bytes(), b'preserve')

    def test_invalid_name_cannot_override_settings(self):
        self.run_cli('create', self.store, self.baseline, 'Name\nonline=1', passes=False)
        self.assertFalse((self.store / 'active.txt').exists())

    def test_rejects_corrupt_save_even_with_valid_zip_checksums(self):
        clean = self.directory / 'clean.zip'
        self.run_cli('export', self.baseline, clean)
        with zipfile.ZipFile(clean) as bundle:
            files = {name: bundle.read(name) for name in bundle.namelist()}
        target = 'fs/savedata0/profile.dat'
        files[target] = bytes(65536)
        manifest = json.loads(files['manifest.json'])
        manifest['files'][target]['sha256'] = hashlib.sha256(files[target]).hexdigest()
        files['manifest.json'] = json.dumps(manifest).encode()
        candidate = self.directory / 'invalid-save.zip'
        with zipfile.ZipFile(candidate, 'w') as archive:
            for name, payload in files.items():
                archive.writestr(name, payload)
        self.run_cli('import', self.store, self.baseline, candidate, passes=False)


if __name__ == '__main__':
    unittest.main()
