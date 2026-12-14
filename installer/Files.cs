// Shades Up for Windows PCs. This tool only replaces an identified Kerosene plugin.
// Copyright (c) 2026 JokerXue. MIT. See CREDITS.md for all contributors.
using System;
using System.IO;
using System.Security.Cryptography;
using System.Diagnostics;

namespace ShadesUp {
    internal enum State { Stock, Installed, Unknown, Missing, WrongHook, BadBackup, NoBackup, BadPackage, Busy, Unsafe }

    internal static class Files {
        internal const string StockHash = "82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96";
        internal const string HookHash = "4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d";
        internal const string BackupName = "Kerosene.asi.shadesup-original.bak";
        internal const string PluginName = "Kerosene.asi";

        internal static string Digest(string path) {
            using (SHA256 sha = SHA256.Create())
            using (var stream = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read))
                return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-", "").ToLowerInvariant();
        }

        static bool Link(string path) {
            return (File.GetAttributes(path) & FileAttributes.ReparsePoint) != 0;
        }

        internal static string Backup(string target) {
            return Path.Combine(Path.GetDirectoryName(target), BackupName);
        }

        static bool Running(string mods) {
            var host = Directory.GetParent(mods);
            if (host == null) return true;
            foreach (var name in new[] { "vodka", "larp", "game_scarlett_master" }) {
                foreach (var process in Process.GetProcessesByName(name)) {
                    using (process) {
                        try {
                            var folder = Path.GetDirectoryName(process.MainModule.FileName);
                            if (String.Equals(folder, host.FullName, StringComparison.OrdinalIgnoreCase) ||
                                String.Equals(folder, Path.Combine(host.FullName, "bin"), StringComparison.OrdinalIgnoreCase))
                                return true;
                        } catch (InvalidOperationException) { }
                          catch (System.ComponentModel.Win32Exception) { return true; }
                    }
                }
            }
            return false;
        }

        internal static State Inspect(string target, string payload) {
            if (String.IsNullOrEmpty(target) || !File.Exists(target)) return State.Missing;
            target = Path.GetFullPath(target);
            var mods = Path.GetDirectoryName(target);
            if (!String.Equals(Path.GetFileName(target), PluginName, StringComparison.OrdinalIgnoreCase) ||
                !String.Equals(Path.GetFileName(mods), "mods", StringComparison.OrdinalIgnoreCase) ||
                Link(target) || Link(mods)) return State.Unsafe;
            if (Running(mods)) return State.Busy;
            var backup = Backup(target);
            var hash = Digest(target);
            if (hash != Release.PluginHash && hash != StockHash) return State.Unknown;
            if (Directory.Exists(backup) || (File.Exists(backup) && (Link(backup) || Digest(backup) != StockHash)))
                return State.BadBackup;
            // Restoration never depends on the new payload or an intact loader.
            if (hash == Release.PluginHash)
                return File.Exists(backup) ? State.Installed : State.NoBackup;
            var hook = Path.Combine(mods, "ViceHook.dll");
            var data = Path.Combine(mods, "Kerosene");
            if (!Directory.Exists(data) || Link(data) || !File.Exists(Path.Combine(data, "banner.png")) ||
                !File.Exists(Path.Combine(data, "locations.txt"))) return State.Missing;
            if (!File.Exists(hook) || Link(hook) || Digest(hook) != HookHash) return State.WrongHook;
            if (!File.Exists(payload) || Link(payload) || Digest(payload) != Release.PluginHash)
                return State.BadPackage;
            return State.Stock;
        }

        internal static void Apply(string target, string payload, State expected) {
            if (expected != State.Stock && expected != State.Installed)
                throw new InvalidOperationException("No valid action.");
            target = Path.GetFullPath(target);
            var detected = Inspect(target, payload);
            if (detected != expected) throw new InvalidOperationException("Selection changed. Please check the file again.");
            bool install = expected == State.Stock;
            var original = Backup(target);
            var incoming = install ? payload : original;
            var wanted = install ? Release.PluginHash : StockHash;
            var before = install ? StockHash : Release.PluginHash;
            string temp = Path.Combine(Path.GetDirectoryName(target), ".shadesup-" + Guid.NewGuid().ToString("N"));
            string previous = temp + ".previous";
            string staged = temp + ".tmp";
            bool created = false;
            try {
                File.Copy(incoming, staged, false);
                created = true;
                if (Digest(staged) != wanted) throw new IOException("Staging check failed.");
                if (install && !File.Exists(original)) {
                    // CreateNew keeps an existing backup even if another copy of the installer is open.
                    File.Copy(target, original, false);
                }
                if (Inspect(target, payload) != expected || !File.Exists(original) || Digest(original) != StockHash)
                    throw new IOException("Files changed during setup.");
                using (var check = new FileStream(target, FileMode.Open, FileAccess.Read, FileShare.None)) { }
                File.Replace(staged, target, previous);
                created = false;
                bool verified = false;
                try {
                    verified = Digest(target) == wanted && Digest(previous) == before && Digest(original) == StockHash;
                    if (!verified) throw new IOException("Verification failed.");
                } finally {
                    if (!verified && File.Exists(previous)) File.Replace(previous, target, null);
                }
                File.Delete(previous);
            } finally {
                if (created && File.Exists(staged)) File.Delete(staged);
            }
        }
    }
}

