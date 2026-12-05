using System;
using System.CodeDom.Compiler;
using System.ComponentModel;
using System.Configuration;
using System.Diagnostics;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Reflection;
using System.Resources;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.Versioning;
using System.Windows.Forms;

[assembly: AssemblyConfiguration("")]
[assembly: AssemblyProduct("M64 to MIDI")]
[assembly: RuntimeCompatibility(WrapNonExceptionThrows = true)]
[assembly: AssemblyTrademark("")]
[assembly: AssemblyTitle("M64 to MIDI")]
[assembly: AssemblyDescription("")]
[assembly: AssemblyCompany("")]
[assembly: AssemblyCopyright("Copyright ©  2013")]
[assembly: AssemblyFileVersion("1.0.0.0")]
[assembly: CompilationRelaxations(8)]
[assembly: Guid("3cd0e927-dd4b-4389-9d7e-e7b66c2a7b0d")]
[assembly: ComVisible(false)]
[assembly: TargetFramework(".NETFramework,Version=v4.0,Profile=Client", FrameworkDisplayName = ".NET Framework 4 Client Profile")]
[assembly: Debuggable(DebuggableAttribute.DebuggingModes.IgnoreSymbolStoreSequencePoints)]
[assembly: AssemblyVersion("1.0.0.0")]
namespace M64_to_MIDI
{
	internal static class Program
	{
		[STAThread]
		private static void Main()
		{
			Application.EnableVisualStyles();
			Application.SetCompatibleTextRenderingDefault(defaultValue: false);
			Application.Run(new main());
		}
	}
}
namespace M64_to_MIDI.Properties
{
	[GeneratedCode("System.Resources.Tools.StronglyTypedResourceBuilder", "4.0.0.0")]
	[CompilerGenerated]
	[DebuggerNonUserCode]
	internal class Resources
	{
		private static ResourceManager resourceMan;

		private static CultureInfo resourceCulture;

		[EditorBrowsable(EditorBrowsableState.Advanced)]
		internal static ResourceManager ResourceManager
		{
			get
			{
				if (object.ReferenceEquals(resourceMan, null))
				{
					ResourceManager resourceManager = new ResourceManager("M64_to_MIDI.Properties.Resources", typeof(Resources).Assembly);
					resourceMan = resourceManager;
				}
				return resourceMan;
			}
		}

		[EditorBrowsable(EditorBrowsableState.Advanced)]
		internal static CultureInfo Culture
		{
			get
			{
				return resourceCulture;
			}
			set
			{
				resourceCulture = value;
			}
		}

		internal Resources()
		{
		}
	}
}
namespace M64_to_MIDI
{
	public class main : Form
	{
		public class SettingsData
		{
			public byte LimitChunks;

			public bool Restrict;
		}

		public class HeaderClass
		{
			public bool[,] ActiveLayers = new bool[16, 16];

			public long ReturnOffset;

			public int TotalTimestamp;

			public int MaxTimestamp;

			public int LoopOffset;

			public short TotalLayers;

			public byte Volume;

			public byte Tempo;

			public bool Valid;
		}

		public class TrackClass
		{
			public long ReturnOffset;

			public int TotalTimestamp;

			public byte Program;

			public byte Pan;
		}

		public class LayerClass
		{
			public long ReturnOffset;

			public long WriteOffset;

			public int TotalTimestamp;
		}

		public class NoteClass
		{
			public int Timestamp;

			public int RestTimestamp;

			public byte Transposition;

			public byte Key;

			public byte Velocity;

			public byte Duration;

			public bool FirstNote = true;

			public bool InJump;
		}

		public class Reverse
		{
			public static short Int16(short value)
			{
				byte[] bytes = BitConverter.GetBytes(value);
				Array.Reverse(bytes);
				return BitConverter.ToInt16(bytes, 0);
			}

			public static int Int32(int value)
			{
				byte[] bytes = BitConverter.GetBytes(value);
				Array.Reverse(bytes);
				return BitConverter.ToInt32(bytes, 0);
			}

			public static int String32(string text)
			{
				int num = 0;
				char[] array = text.ToCharArray();
				char[] array2 = array;
				foreach (char c in array2)
				{
					num = (num << 8) + c;
				}
				byte[] bytes = BitConverter.GetBytes(num);
				Array.Reverse(bytes);
				return BitConverter.ToInt32(bytes, 0);
			}
		}

		public class WriteControl
		{
			public static void Pan(BinaryWriter bw, byte track, int delta, byte pan)
			{
				WriteDelta(bw, delta);
				bw.Write(FirstByte(0xB0 | track));
				bw.Write(FirstByte(10));
				bw.Write(pan);
			}

			public static void Volume(BinaryWriter bw, byte track, int delta, byte volume)
			{
				WriteDelta(bw, delta);
				bw.Write(FirstByte(0xB0 | track));
				bw.Write(FirstByte(7));
				if (volume > 127)
				{
					volume = 127;
				}
				bw.Write(volume);
			}

			public static void Program(BinaryWriter bw, byte track, int delta, byte program)
			{
				WriteDelta(bw, delta);
				bw.Write(FirstByte(0xC0 | track));
				bw.Write(program);
			}
		}

		private IContainer components;

		private Button open;

		private TextBox file;

		private Button about;

		private Button convert;

		public ComboBox ChunkSelection;

		public CheckBox Restrict;

		public static SettingsData Settings = new SettingsData();

		public static HeaderClass HeaderData = new HeaderClass();

		public static TrackClass TrackData = new TrackClass();

		public static LayerClass LayerData = new LayerClass();

		public static NoteClass NoteData = new NoteClass();

		protected override void Dispose(bool disposing)
		{
			if (disposing && components != null)
			{
				components.Dispose();
			}
			base.Dispose(disposing);
		}

		private void InitializeComponent()
		{
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(M64_to_MIDI.main));
			this.open = new System.Windows.Forms.Button();
			this.file = new System.Windows.Forms.TextBox();
			this.about = new System.Windows.Forms.Button();
			this.convert = new System.Windows.Forms.Button();
			this.Restrict = new System.Windows.Forms.CheckBox();
			this.ChunkSelection = new System.Windows.Forms.ComboBox();
			base.SuspendLayout();
			this.open.Location = new System.Drawing.Point(12, 12);
			this.open.Name = "open";
			this.open.Size = new System.Drawing.Size(75, 23);
			this.open.TabIndex = 0;
			this.open.Text = "Open";
			this.open.UseVisualStyleBackColor = true;
			this.open.Click += new System.EventHandler(this.open_Click);
			this.file.Location = new System.Drawing.Point(93, 14);
			this.file.Name = "file";
			this.file.Size = new System.Drawing.Size(369, 20);
			this.file.TabIndex = 1;
			this.about.Location = new System.Drawing.Point(387, 40);
			this.about.Name = "about";
			this.about.Size = new System.Drawing.Size(75, 23);
			this.about.TabIndex = 3;
			this.about.Text = "About";
			this.about.UseVisualStyleBackColor = true;
			this.about.Click += new System.EventHandler(this.about_Click);
			this.convert.Location = new System.Drawing.Point(12, 40);
			this.convert.Name = "convert";
			this.convert.Size = new System.Drawing.Size(75, 23);
			this.convert.TabIndex = 4;
			this.convert.Text = "Convert";
			this.convert.UseVisualStyleBackColor = true;
			this.convert.Click += new System.EventHandler(this.convert_Click_1);
			this.Restrict.AutoSize = true;
			this.Restrict.Location = new System.Drawing.Point(93, 44);
			this.Restrict.Name = "Restrict";
			this.Restrict.Size = new System.Drawing.Size(129, 17);
			this.Restrict.TabIndex = 5;
			this.Restrict.Text = "Restrict Track Length";
			this.Restrict.UseVisualStyleBackColor = true;
			this.Restrict.CheckedChanged += new System.EventHandler(this.restrict_CheckedChanged);
			this.ChunkSelection.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.ChunkSelection.Items.AddRange(new object[3] { "Whole Sequence", "Before Loop Only", "After Loop Only" });
			this.ChunkSelection.Location = new System.Drawing.Point(228, 40);
			this.ChunkSelection.Name = "ChunkSelection";
			this.ChunkSelection.Size = new System.Drawing.Size(153, 21);
			this.ChunkSelection.TabIndex = 6;
			this.ChunkSelection.SelectedIndexChanged += new System.EventHandler(this.ChunkSelection_SelectedIndexChanged);
			base.AutoScaleDimensions = new System.Drawing.SizeF(6f, 13f);
			base.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			base.ClientSize = new System.Drawing.Size(474, 75);
			base.Controls.Add(this.ChunkSelection);
			base.Controls.Add(this.Restrict);
			base.Controls.Add(this.convert);
			base.Controls.Add(this.about);
			base.Controls.Add(this.file);
			base.Controls.Add(this.open);
			base.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedSingle;
			base.Icon = (System.Drawing.Icon)resources.GetObject("$this.Icon");
			base.MaximizeBox = false;
			base.MinimizeBox = false;
			base.Name = "main";
			this.Text = "M64 to MIDI - By Skelux";
			base.ResumeLayout(false);
			base.PerformLayout();
		}

		public main()
		{
			InitializeComponent();
			ChunkSelection.SelectedIndex = 0;
		}

		public static byte FirstByte(int value)
		{
			byte[] bytes = BitConverter.GetBytes(value);
			return bytes[0];
		}

		public static void Advance(BinaryReader br, int value)
		{
			br.BaseStream.Position += value;
		}

		public static void ReadHeader(BinaryReader br)
		{
			while (br.BaseStream.Position < br.BaseStream.Length)
			{
				byte b = br.ReadByte();
				if (b >= 144 && b <= 159)
				{
					Advance(br, 2);
				}
				switch (b)
				{
				case 196:
					return;
				case 200:
					Advance(br, 1);
					break;
				}
				if (b == 211)
				{
					Advance(br, 1);
					HeaderData.Valid = true;
				}
				if (b == 213)
				{
					Advance(br, 1);
				}
				if (b == 214)
				{
					Advance(br, 2);
				}
				if (b == 215)
				{
					Advance(br, 2);
				}
				if (b == 217)
				{
					Advance(br, 1);
				}
				if (b == 219)
				{
					HeaderData.Volume = br.ReadByte();
				}
				if (b == 221)
				{
					HeaderData.Tempo = br.ReadByte();
				}
				if (b == 249)
				{
					Advance(br, 2);
				}
				if (b == 250)
				{
					Advance(br, 2);
				}
				if (b == 251)
				{
					HeaderData.LoopOffset = Reverse.Int16(br.ReadInt16()) & 0xFFFF;
				}
				if (b == 253)
				{
					HeaderData.MaxTimestamp += ReadParameter(br);
				}
				if (b == byte.MaxValue)
				{
					break;
				}
			}
		}

		public static void ReadNote(BinaryReader br, byte by)
		{
			int value = 0;
			if (by >= 0 && by <= 63)
			{
				value = by;
				NoteData.Timestamp = ReadParameter(br);
				NoteData.Velocity = br.ReadByte();
				NoteData.Duration = br.ReadByte();
			}
			if (by >= 64 && by <= 127)
			{
				value = by - 64;
				NoteData.Timestamp = ReadParameter(br);
				NoteData.Velocity = br.ReadByte();
			}
			if (by >= 128 && by <= 191)
			{
				value = by - 128;
				NoteData.Velocity = br.ReadByte();
				NoteData.Duration = br.ReadByte();
			}
			NoteData.Key = FirstByte(value);
			LayerData.TotalTimestamp += NoteData.Timestamp;
		}

		public static short ReadParameter(BinaryReader br)
		{
			int num = br.ReadByte();
			if ((num & 0x80) == 128)
			{
				num = (num << 8) + br.ReadByte();
				if ((num & 0x7F80) == 0)
				{
					num = 192;
					br.BaseStream.Position--;
				}
			}
			byte[] bytes = BitConverter.GetBytes(num & 0x7FFF);
			return BitConverter.ToInt16(bytes, 0);
		}

		public static void ConvertHeader(BinaryReader br, BinaryWriter bw, byte track, byte layer)
		{
			if (Settings.LimitChunks == 2)
			{
				br.BaseStream.Position = HeaderData.LoopOffset;
			}
			while (br.BaseStream.Position < br.BaseStream.Length)
			{
				byte b = br.ReadByte();
				if (b >= 144 && b <= 159)
				{
					if (b == (0x90 | track))
					{
						if (HeaderData.TotalTimestamp > LayerData.TotalTimestamp)
						{
							NoteData.RestTimestamp = HeaderData.TotalTimestamp - LayerData.TotalTimestamp;
						}
						HeaderData.ReturnOffset = br.BaseStream.Position + 2;
						br.BaseStream.Position = Reverse.Int16(br.ReadInt16()) & 0xFFFF;
						ConvertTrack(br, bw, track, layer);
						br.BaseStream.Position = HeaderData.ReturnOffset;
					}
					else
					{
						Advance(br, 2);
					}
				}
				switch (b)
				{
				case 196:
					return;
				case 200:
					Advance(br, 1);
					break;
				}
				if (b == 211)
				{
					Advance(br, 1);
				}
				if (b == 213)
				{
					Advance(br, 1);
				}
				if (b == 214)
				{
					Advance(br, 2);
				}
				if (b == 215)
				{
					Advance(br, 2);
				}
				if (b == 217)
				{
					Advance(br, 1);
				}
				if (b == 219)
				{
					Advance(br, 1);
				}
				if (b == 221)
				{
					Advance(br, 1);
				}
				if (b == 249)
				{
					Advance(br, 2);
				}
				if (b == 250)
				{
					Advance(br, 2);
				}
				if (b == 251)
				{
					Advance(br, 2);
				}
				if (b == 253)
				{
					HeaderData.TotalTimestamp += ReadParameter(br);
				}
				if (b == byte.MaxValue || (Settings.LimitChunks == 1 && br.BaseStream.Position >= HeaderData.LoopOffset))
				{
					break;
				}
			}
		}

		public static void ConvertTrack(BinaryReader br, BinaryWriter bw, byte track, byte layer)
		{
			while (br.BaseStream.Position < br.BaseStream.Length)
			{
				byte b = br.ReadByte();
				if (b >= 144 && b <= 159)
				{
					if (b == (0x90 | layer))
					{
						TrackData.ReturnOffset = br.BaseStream.Position + 2;
						br.BaseStream.Position = Reverse.Int16(br.ReadInt16()) & 0xFFFF;
						ConvertLayer(br, bw, track, layer);
						br.BaseStream.Position = TrackData.ReturnOffset;
						if (!HeaderData.ActiveLayers[track, b & 0xF])
						{
							HeaderData.TotalLayers++;
						}
						HeaderData.ActiveLayers[track, b & 0xF] = true;
					}
					else
					{
						Advance(br, 2);
					}
				}
				if (b == 193)
				{
					TrackData.Program = br.ReadByte();
				}
				if (b == 194)
				{
					Advance(br, 2);
				}
				if (b == 198)
				{
					Advance(br, 1);
				}
				if (b == 200)
				{
					Advance(br, 1);
				}
				if (b == 202)
				{
					Advance(br, 1);
				}
				if (b == 204)
				{
					Advance(br, 2);
				}
				if (b == 208)
				{
					Advance(br, 1);
				}
				if (b == 211)
				{
					Advance(br, 1);
				}
				if (b == 212)
				{
					Advance(br, 1);
				}
				if (b == 216)
				{
					Advance(br, 1);
				}
				if (b == 220)
				{
					Advance(br, 1);
				}
				if (b == 221)
				{
					TrackData.Pan = br.ReadByte();
				}
				if (b == 223)
				{
					Advance(br, 1);
				}
				if (b == 224)
				{
					Advance(br, 1);
				}
				if (b == 229)
				{
					Advance(br, 1);
				}
				if (b == 233)
				{
					Advance(br, 1);
				}
				if (b == 250)
				{
					Advance(br, 2);
				}
				if (b == 251)
				{
					Advance(br, 2);
				}
				if (b == 253)
				{
					TrackData.TotalTimestamp += ReadParameter(br);
				}
				if (b == 254)
				{
					Advance(br, 1);
				}
				if (b == byte.MaxValue)
				{
					break;
				}
			}
		}

		public static void ConvertLayer(BinaryReader br, BinaryWriter bw, byte track, byte layer)
		{
			NoteData.FirstNote = true;
			while (br.BaseStream.Position < br.BaseStream.Length)
			{
				byte b = br.ReadByte();
				if (b >= 0 && b <= 191)
				{
					ReadNote(br, b);
					WriteNote(bw, track);
					NoteData.RestTimestamp = 0;
					NoteData.FirstNote = false;
				}
				if (b == 192)
				{
					short num = ReadParameter(br);
					NoteData.RestTimestamp += num;
					LayerData.TotalTimestamp += num;
				}
				if (b == 194)
				{
					NoteData.Transposition = br.ReadByte();
				}
				if (b == 252)
				{
					LayerData.ReturnOffset = br.BaseStream.Position + 2;
					br.BaseStream.Position = Reverse.Int16(br.ReadInt16()) & 0xFFFF;
					NoteData.InJump = true;
				}
				if (b == byte.MaxValue)
				{
					if (!NoteData.InJump)
					{
						break;
					}
					br.BaseStream.Position = LayerData.ReturnOffset;
					NoteData.InJump = false;
				}
				if (LayerData.TotalTimestamp >= HeaderData.MaxTimestamp && Settings.Restrict)
				{
					break;
				}
			}
		}

		public static void WriteMeta(BinaryWriter bw, int delta, int value)
		{
			WriteDelta(bw, delta);
			bw.Write(FirstByte(255));
			bw.Write(FirstByte(value));
		}

		public static void WriteDelta(BinaryWriter bw, int delta)
		{
			int num = 0;
			for (byte b = 0; b < 4; b++)
			{
				byte b2 = FirstByte(delta << (int)b >> 8 * b);
				if (b == 0)
				{
					num |= (b2 & 0x7F) << 8 * b;
				}
				else if (b2 != 0)
				{
					num |= ((b2 | 0x80) & 0xFF) << 8 * b;
				}
			}
			byte[] bytes = BitConverter.GetBytes(num);
			if (bytes[3] != 0)
			{
				bw.Write(Reverse.Int32(BitConverter.ToInt32(bytes, 0)));
			}
			else if (bytes[2] != 0)
			{
				bw.Write(bytes[2]);
				bw.Write(bytes[1]);
				bw.Write(bytes[0]);
			}
			else if (bytes[1] != 0)
			{
				bw.Write(Reverse.Int16(BitConverter.ToInt16(bytes, 0)));
			}
			else
			{
				bw.Write(bytes[0]);
			}
		}

		public static void WriteNote(BinaryWriter bw, byte track)
		{
			WriteDelta(bw, NoteData.RestTimestamp);
			if (NoteData.FirstNote)
			{
				bw.Write(FirstByte(0x90 | track));
			}
			bw.Write(FirstByte(NoteData.Key + NoteData.Transposition + 21));
			bw.Write(NoteData.Velocity);
			WriteDelta(bw, NoteData.Timestamp);
			bw.Write(FirstByte(NoteData.Key + NoteData.Transposition + 21));
			bw.Write(FirstByte(0));
		}

		public static void StartMIDIHeader(BinaryWriter bw)
		{
			bw.Write(Reverse.String32("MThd"));
			bw.Write(Reverse.Int32(6));
			bw.Write(Reverse.Int16(1));
			bw.Write(Reverse.Int16(0));
			bw.Write(Reverse.Int16(48));
		}

		public static void FinishMIDIHeader(BinaryWriter bw)
		{
			bw.BaseStream.Position = 10L;
			bw.Write(Reverse.Int16(++HeaderData.TotalLayers));
		}

		public static void StartMIDISettings(BinaryWriter bw)
		{
			bw.Write(Reverse.String32("MTrk"));
			bw.Write(Reverse.Int32(25));
			WriteMeta(bw, 0, 88);
			bw.Write(FirstByte(4));
			bw.Write(FirstByte(4));
			bw.Write(FirstByte(2));
			bw.Write(FirstByte(24));
			bw.Write(FirstByte(8));
			WriteMeta(bw, 0, 89);
			bw.Write(FirstByte(2));
			bw.Write(FirstByte(0));
			bw.Write(FirstByte(0));
			WriteMeta(bw, 0, 81);
			bw.Write(Reverse.Int32(0));
			bw.Write(Reverse.Int32(16723712));
		}

		public static void FinishMIDISettings(BinaryWriter bw)
		{
			bw.BaseStream.Position = 39L;
			bw.Write(Reverse.Int32((60000000 / (HeaderData.Tempo & 0xFF)) | 0x3000000));
		}

		public static void StartMIDITrack(BinaryWriter bw, byte track)
		{
			bw.Write(Reverse.String32("MTrk"));
			bw.Write(Reverse.Int32(0));
			LayerData.WriteOffset = bw.BaseStream.Position;
			WriteMeta(bw, 0, 3);
			bw.Write(FirstByte(0));
			WriteControl.Program(bw, track, 0, 0);
			WriteControl.Volume(bw, track, 0, 127);
			WriteControl.Pan(bw, track, 0, 0);
		}

		public static void FinishMIDITrack(BinaryWriter bw, byte track)
		{
			bw.Write(Reverse.Int32(16723712));
			long value = bw.BaseStream.Position - LayerData.WriteOffset;
			bw.BaseStream.Position = LayerData.WriteOffset - 4;
			byte[] bytes = BitConverter.GetBytes(value);
			bw.Write(Reverse.Int32(BitConverter.ToInt32(bytes, 0)));
			bw.BaseStream.Position = LayerData.WriteOffset + 4;
			WriteControl.Program(bw, track, 0, TrackData.Program);
			bw.BaseStream.Position = LayerData.WriteOffset + 11;
			WriteControl.Pan(bw, track, 0, TrackData.Pan);
			if (LayerData.TotalTimestamp > 0)
			{
				bw.BaseStream.Position = bw.BaseStream.Length;
			}
			else
			{
				bw.BaseStream.Position = bw.BaseStream.Length - 27;
			}
		}

		private void open_Click(object sender, EventArgs e)
		{
			OpenFileDialog openFileDialog = new OpenFileDialog();
			openFileDialog.Title = "Open sequence file";
			openFileDialog.Filter = "All Files|*.*";
			if (openFileDialog.ShowDialog() == DialogResult.OK)
			{
				file.Text = openFileDialog.FileName;
			}
			openFileDialog.Dispose();
		}

		private void convert_Click_1(object sender, EventArgs e)
		{
			if (!File.Exists(file.Text))
			{
				MessageBox.Show("Load a valid M64 file first!", "Error!", MessageBoxButtons.OK, MessageBoxIcon.Hand);
				return;
			}
			string text = ".mid";
			if (Settings.LimitChunks == 1)
			{
				text = ".0.mid";
			}
			if (Settings.LimitChunks == 2)
			{
				text = ".1.mid";
			}
			File.Delete(file.Text + text);
			FileStream fileStream = new FileStream(file.Text, FileMode.Open, FileAccess.Read);
			FileStream fileStream2 = File.Create(file.Text + text);
			BinaryReader binaryReader = new BinaryReader(fileStream);
			BinaryWriter binaryWriter = new BinaryWriter(fileStream2);
			ReadHeader(binaryReader);
			if (!HeaderData.Valid)
			{
				MessageBox.Show("This is not a valid M64 file!", "Error!", MessageBoxButtons.OK, MessageBoxIcon.Hand);
				return;
			}
			StartMIDIHeader(binaryWriter);
			StartMIDISettings(binaryWriter);
			for (byte b = 0; b < 16; b++)
			{
				for (byte b2 = 0; b2 < 16; b2++)
				{
					HeaderData.TotalTimestamp = 0;
					binaryReader.BaseStream.Position = 0L;
					StartMIDITrack(binaryWriter, b);
					ConvertHeader(binaryReader, binaryWriter, b, b2);
					FinishMIDITrack(binaryWriter, b);
					TrackData = new TrackClass();
					LayerData = new LayerClass();
					NoteData = new NoteClass();
				}
			}
			FinishMIDIHeader(binaryWriter);
			FinishMIDISettings(binaryWriter);
			binaryReader.Close();
			binaryWriter.Close();
			fileStream.Close();
			fileStream2.Close();
			HeaderData = new HeaderClass();
			MessageBox.Show("Conversion to MIDI complete!", "Done!", MessageBoxButtons.OK, MessageBoxIcon.None);
		}

		private void about_Click(object sender, EventArgs e)
		{
			MessageBox.Show("This program interprets the music format used in many first-party N64 games \nsuch as Super Mario 64, Mario Kart 64 or Star Fox 64, and outputs a MIDI file.", "About", MessageBoxButtons.OK, MessageBoxIcon.None);
		}

		private void restrict_CheckedChanged(object sender, EventArgs e)
		{
			Settings.Restrict = Restrict.Checked;
		}

		private void ChunkSelection_SelectedIndexChanged(object sender, EventArgs e)
		{
			Settings.LimitChunks = FirstByte(ChunkSelection.SelectedIndex);
		}
	}
}
namespace M64_to_MIDI.Properties
{
	[CompilerGenerated]
	[GeneratedCode("Microsoft.VisualStudio.Editors.SettingsDesigner.SettingsSingleFileGenerator", "10.0.0.0")]
	internal sealed class Settings : ApplicationSettingsBase
	{
		private static Settings defaultInstance = (Settings)SettingsBase.Synchronized(new Settings());

		public static Settings Default => defaultInstance;
	}
}
