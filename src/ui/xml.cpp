#include <string>

std::string ui_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Window Title="pickpkt" Width="1450" Height="850" MinWidth="1050" Theme="theme.xml">
	<vbox>
		<Border Class="top-navbar" Padding="6">
			<Hbox Spacing="12">
				<Spacer Slot.Fill="0.2"/>
				<Label Class="app-title" Slot.VAlign="Center" Wrap="false" Text="PickPkt" TextAlign="Center" Markdown="true" Selectable="false" TextSize="17">**P2PC** - Code Sync Application</Label>
				<Border Class="node-pill" Metric.CornerRadius="14" Padding="8" Slot.VAlign="Center">
					<Label Class="muted-label" TextSize="13" Text="Node: 866791">Node-f231ef</Label>
				</Border>
				<Spacer Slot.Fill="16"/>
				<Button Slot.VAlign="Center" Text="INSERT" Name="InsertButton" Class="insert-action" OnClicked="chunk.InsertButton"/>
				<Button Slot.VAlign="Center" Text="RAW" Name="InsertModeButton" Class="mode-toggle" OnClicked="chunk.InsertModeButton"/>
				<TextInput Name="Search_Peers" Class="peer-search" Slot.VAlign="Center" Width="200" Placeholder="Enter Peer Name" Height="36"/>
				<Button Text="Light" Slot.VAlign="Center" Class="mode-toggle" OnClicked="LightToggle"/>
				<Spacer Slot.Fill="1"/>
			</Hbox>
		</Border>
		<Splitter Height="120" Slot.HAlign="Fill" Slot.VAlign="Fill" Slot.Fill="1" Metric.CornerRadius="0" Metric.BorderWidth="0" Metric.Spacing="0" Metric.Indent="0" Metric.SplitterSize="8" Metric.CheckSize="0">
			<vbox Slot.Fill="0.5">
				<Border>
					<vbox>
						<Border Class="local-header" Padding="14,4,8,4">
							<Hbox Spacing="6">
								<Label Class="local-accent" TextSize="14" Markdown="true" Slot.VAlign="Center" Wrap="false">**YOU**</Label>
								<Label Class="local-accent" TextSize="14" Slot.VAlign="Center">My Root:</Label>
								<Label Name="LocalPath" Class="normal-label" TextSize="14" Slot.VAlign="Center">No Root exists</Label>
								<Spacer Slot.Fill="1"/>
								<Button Style="Primary" Metric.CornerRadius="8" OnClicked="editor.save">Save</Button>
								<Border Class="node-pill" Padding="14,6,14,6">
									<Label TextSize="11" Class="muted-label">In SYNC 5 files</Label>
								</Border>
							</Hbox>
						</Border>
						<Border Class="local-pathbar" Padding="8,0,8,0">
							<Hbox Height="29">
								<Label TextSize="14" Class="local-accent" Name="Local_FolderName" Markdown="true" Wrap="false" Slot.VAlign="Center">**src** /</Label>
								<Label TextSize="14" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="LocalCurrentFile">sync.cpp</Label>
							</Hbox>
						</Border>
					</vbox>
				</Border>
				<Hbox Slot.Fill="20">
					<TreeView Slot.Fill="0.3" Name="local_file_explorer" Class="local-tree"/>
					<TextEditor Name="local_code" Language="C++" LineNumbers="true" TextSize="13" Slot.Fill="1" Class="local-editor"/>
				</Hbox>
			</vbox>
			<vbox Slot.Fill="0.5">
				<Border>
					<vbox>
						<Border Class="peer-header" Padding="14,4,8,4">
							<Hbox Spacing="4" Name="peer-buttons-container">
							</Hbox>
						</Border>
						<Border Class="peer-pathbar" Padding="8,0,8,0">
							<Hbox Height="29">
								<Label TextSize="14" Class="peer-accent" Markdown="true" Wrap="false" Slot.VAlign="Center" Name="Parent_PeerPath"></Label>
								<Label TextSize="14" Class="peer-accent" Wrap="false" Slot.VAlign="Center" Name="PeerPath">/</Label>
								<Label TextSize="14" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="PeerCurrentFile"></Label>
							</Hbox>
						</Border>
					</vbox>
				</Border>
				<Hbox Slot.Fill="20">
					<TreeView Slot.Fill="0.3" Name="peer_file_explorer" Class="peer-tree"/>
					<TextEditor Name="peer_code" Language="C++" LineNumbers="true" ReadOnly="true" TextSize="13" Slot.Fill="1" Class="peer-editor"/>
				</Hbox>
			</vbox>
		</Splitter>
	</vbox>
</Window>
)XML"};

std::string theme_xml{R"XML(<?xml version="1.0" encoding="UTF-8"?>
<Theme Name="pickpkt-dark" Base="Dark" Accent="#2DD4A7" CornerRadius="8">

    <Colors
        Window="#0A0B0D" Panel="#101215" Border="#24272C"
        Text="#E4E6EA" TextDisabled="#7C828C" TextPlaceholder="#6B717B"
        Accent="#2DD4A7" AccentHovered="#4BE3BA" AccentPressed="#20B18B" AccentText="#04140F"
        Control="#16181C" ControlHovered="#1E2126" ControlPressed="#272B32" ControlBorder="#2A2E35"
        Input="#14161A" Focus="#2DD4A7" Selection="#14352D" RowHovered="#16191D"
        Separator="#24272C" Header="#0D0F11" HeaderHovered="#16191D"
        Popup="#121418" PopupBorder="#2A2E35"
        Tooltip="#1E2126" TooltipText="#F0F2F5"
        Success="#3DDC97" Warning="#F0B04C" Danger="#F07178" Link="#7AA7FF"
        Code="#0E1013" SearchMatch="#4A3B1C" SearchCurrent="#6B5224"
    />

    <Metrics CornerRadius="8" ControlHeight="32" FontSize="14" Spacing="8" RowHeight="30" ScrollbarSize="10"/>

    <Syntax
        Keyword="#82A8FF" String="#9CC4FF" Number="#FF8A80" Comment="#6F7782"
        Function="#7CC4F5" Type="#4FD1C0" Punctuation="#D8DBE0" Directive="#82A8FF"
    />

    <!-- ===== Chrome ===== -->
    <Style Widget="Border" Class="top-navbar"     Panel="#0C0D10" Border="#24272C"/>
    <Style Widget="Border" Class="status-bar"     Panel="#0C0D10" Border="#24272C"/>
    <Style Widget="Border" Class="breadcrumb-bar" Panel="#0C0D10" Border="#24272C"/>
    <Style Widget="Border" Class="local-header"   Panel="#0C0D10" Border="#24272C"/>
    <Style Widget="Border" Class="peer-header"    Panel="#0C0D10" Border="#24272C"/>

    <!-- ===== Badges & pills ===== -->
    <Style Widget="Label" Class="badge-you"     Panel="#133A2E" Text="#3DDC97" CornerRadius="4"/>
    <Style Widget="Label" Class="badge-peers"   Panel="#23262B" Text="#AEB4BE" CornerRadius="4"/>
    <Style Widget="Label" Class="badge-new"     Panel="#23262B" Text="#E4E6EA" CornerRadius="4"/>
    <Style Widget="Label" Class="badge-differs" Panel="#3A2D12" Text="#F0B04C" CornerRadius="4"/>

    <Style Widget="Button" Class="peer-pill"
           Control="#101215" ControlHovered="#16191D" ControlPressed="#1E2126"
           ControlBorder="#2A2E35" Text="#D5D8DD" CornerRadius="20"/>
    <Style Widget="Button" Class="peer-pill-selected"
           Control="#16191D" ControlHovered="#1E2126" ControlPressed="#272B32"
           ControlBorder="#C9CDD4" Text="#F0F2F5" CornerRadius="20"/>

    <Style Widget="Label" Class="status-online"  Text="#3DDC97"/>
    <Style Widget="Label" Class="status-offline" Text="#7C828C"/>

    <!-- ===== File trees ===== -->
    <Style Widget="TreeView" Class="local-tree"
           Panel="#0A0B0D" Text="#C9CDD4" Border="#24272C"
           Selection="#123329" RowHovered="#14171B" Accent="#2DD4A7"/>
    <Style Widget="TreeView" Class="peer-tree"
           Panel="#0A0B0D" Text="#C9CDD4" Border="#24272C"
           Selection="#1B2A3D" RowHovered="#14171B" Accent="#E4E6EA"/>

    <!-- ===== Editors ===== -->
    <Style Widget="TextEditor" Class="local-editor"
           Panel="#0A0B0D" Text="#E4E6EA" Border="#24272C"
           Selection="#14352D" Focus="#2DD4A7" Accent="#F0B04C"/>
    <Style Widget="TextEditor" Class="peer-editor"
           Panel="#0A0B0D" Text="#E4E6EA" Border="#24272C"
           Selection="#1B2A3D" Focus="#7AA7FF" Accent="#F0B04C"/>

    <!-- ===== Chunk cards ===== -->
    <Style Widget="Border" Class="chunk"         Panel="#0A0B0D" Border="#24272C" Accent="#2A2E35"/>
    <!-- Chunk that differs from the peer: amber left rail -->
    <Style Widget="Border" Class="chunk-differs" Panel="#0A0B0D" Border="#24272C" Accent="#F0B04C"/>
    <!-- Highlighted peer chunk that can be moved to cursor -->
    <Style Widget="Border" Class="chunk-movable" Panel="#15171B" Border="#24272C" Accent="#C9CDD4"/>
    <!-- Insertion preview at the cursor: teal, dashed -->
    <Style Widget="Border" Class="insert-preview" Panel="#0D2623" Border="#2DD4A7" Accent="#2DD4A7"/>

    <Style Widget="Label" Class="chunk-title"         Text="#9AA0AA"/>
    <Style Widget="Label" Class="chunk-differs-label" Text="#F0B04C"/>

    <!-- ===== Labels ===== -->
    <Style Widget="Label" Class="local-accent" Text="#F0B04C"/>
    <Style Widget="Label" Class="peer-accent"  Text="#7AA7FF"/>
    <Style Widget="Label" Class="muted-label"  Text="#7C828C"/>
    <Style Widget="Label" Class="app-title"    Text="#F0F2F5"/>
    <Style Widget="Label" Class="line-number"  Text="#5F656F"/>

    <!-- ===== Buttons ===== -->
    <!-- Teal "Move" confirm button -->
    <Style Widget="Button" Class="insert-action"
           Accent="#2DD4A7" AccentHovered="#4BE3BA" AccentPressed="#20B18B"
           AccentText="#04140F" CornerRadius="4"/>
    <!-- Cream "Move to cursor" button -->
    <Style Widget="Button" Class="move-to-cursor"
           Control="#E8E1D2" ControlHovered="#F3EDE0" ControlPressed="#D6CFBF"
           ControlBorder="#E8E1D2" Text="#1A1A1A" CornerRadius="4"/>
    <!-- Chunks / Raw segmented toggle -->
    <Style Widget="Button" Class="mode-toggle"
           Control="#1B1D21" ControlHovered="#23262B" ControlPressed="#16181C"
           ControlBorder="#2A2E35" Text="#D5D8DD" CornerRadius="6"/>
    <Style Widget="Button" Class="cancel-action"
           Control="#0A0B0D" ControlHovered="#16191D" ControlPressed="#1E2126"
           ControlBorder="#0A0B0D" Text="#7C828C" CornerRadius="4"/>

    <!-- ===== Search & shortcut hint ===== -->
    <Style Widget="TextInput" Class="global-search"
           Input="#101215" Border="#24272C" Text="#E4E6EA"
           TextPlaceholder="#6B717B" Focus="#2DD4A7" CornerRadius="8"/>
    <Style Widget="Label" Class="kbd-hint" Panel="#14161A" Text="#AEB4BE" CornerRadius="4"/>

</Theme>
)XML"};
