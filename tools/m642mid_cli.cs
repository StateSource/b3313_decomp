// Headless batch driver for m642mid.exe ("M64 to MIDI" by Skelux).
// The original app is a WinForms GUI: it opens a file dialog and pops a
// MessageBox per conversion, so it can't be scripted. All of its actual
// conversion logic lives in public static methods on M64_to_MIDI.main,
// so we replicate the Convert button's body here without any dialogs.
//
// Build (from the repo root):
//   C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /platform:x86 ^
//       /out:tools\m642mid_cli.exe tools\m642mid_cli.cs ^
//       /r:m642mid.exe
using System;
using System.IO;
using M64_to_MIDI;

static class Driver
{
    // limit: 0 = whole sequence, 1 = before loop only, 2 = after loop only.
    static int Convert(string inPath, string outPath, byte limit, bool restrict)
    {
        main.Settings.LimitChunks = limit;
        main.Settings.Restrict = restrict;
        main.HeaderData = new main.HeaderClass();
        main.TrackData = new main.TrackClass();
        main.LayerData = new main.LayerClass();
        main.NoteData = new main.NoteClass();

        using (BinaryReader br = new BinaryReader(File.OpenRead(inPath)))
        using (BinaryWriter bw = new BinaryWriter(File.Create(outPath)))
        {
            main.ReadHeader(br);
            if (!main.HeaderData.Valid)
            {
                File.Delete(outPath);
                return 1; // "This is not a valid M64 file!"
            }
            main.StartMIDIHeader(bw);
            main.StartMIDISettings(bw);
            for (byte track = 0; track < 16; track++)
            {
                for (byte layer = 0; layer < 16; layer++)
                {
                    main.HeaderData.TotalTimestamp = 0;
                    br.BaseStream.Position = 0L;
                    main.StartMIDITrack(bw, track);
                    main.ConvertHeader(br, bw, track, layer);
                    main.FinishMIDITrack(bw, track);
                    main.TrackData = new main.TrackClass();
                    main.LayerData = new main.LayerClass();
                    main.NoteData = new main.NoteClass();
                }
            }
            main.FinishMIDIHeader(bw);
            main.FinishMIDISettings(bw);
        }
        main.HeaderData = new main.HeaderClass();
        return 0;
    }

    static int Main(string[] argv)
    {
        // The assembly's display name is "M64 to MIDI" but the shipped file is
        // m642mid.exe, so the default probe fails; resolve it explicitly.
        AppDomain.CurrentDomain.AssemblyResolve += delegate(object s, ResolveEventArgs e)
        {
            if (e.Name.StartsWith("M64 to MIDI"))
            {
                string self = System.Reflection.Assembly.GetExecutingAssembly().Location;
                string[] cands =
                {
                    Path.Combine(Path.GetDirectoryName(self), "..", "m642mid.exe"),
                    Path.Combine(Directory.GetCurrentDirectory(), "m642mid.exe"),
                    Path.Combine(Path.GetDirectoryName(self), "m642mid.exe"),
                };
                foreach (string c in cands)
                {
                    if (File.Exists(c))
                    {
                        return System.Reflection.Assembly.LoadFrom(Path.GetFullPath(c));
                    }
                }
            }
            return null;
        };
        if (argv.Length < 1)
        {
            Console.Error.WriteLine(
                "usage: m642mid_cli [-o outdir] [-c 0|1|2] [-r] file.m64 ...");
            return 2;
        }
        string outDir = null;
        byte limit = 0;
        bool restrict = false;
        var files = new System.Collections.Generic.List<string>();
        for (int i = 0; i < argv.Length; i++)
        {
            switch (argv[i])
            {
                case "-o": outDir = argv[++i]; break;
                case "-c": limit = byte.Parse(argv[++i]); break;
                case "-r": restrict = true; break;
                default: files.Add(argv[i]); break;
            }
        }
        if (outDir != null) Directory.CreateDirectory(outDir);

        int bad = 0;
        foreach (string f in files)
        {
            string name = Path.GetFileNameWithoutExtension(f) + ".mid";
            string outPath = outDir != null ? Path.Combine(outDir, name)
                                            : f + ".mid";
            int rc = 0;
            try
            {
                rc = Convert(f, outPath, limit, restrict);
            }
            catch (Exception ex)
            {
                // The original app dies on malformed sequences; keep going.
                rc = 2;
                Console.Error.WriteLine("error " + f + ": " + ex.GetType().Name);
                try { if (File.Exists(outPath)) File.Delete(outPath); } catch { }
            }
            if (rc != 0)
            {
                bad++;
                Console.Error.WriteLine("invalid m64: " + f);
            }
            else
            {
                Console.WriteLine(name + " " + new FileInfo(outPath).Length);
            }
        }
        return bad == 0 ? 0 : 1;
    }
}
