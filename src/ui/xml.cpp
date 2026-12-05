#include <string>

std::string ui_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Window Title="pickpkt" Width="1450" Height="850" MinWidth="1050" Theme="theme.xml">
	<VBox Spacing="0">
		<!-- Top bar -->
		<Border Class="top-navbar" Padding="16,8">
			<HBox Spacing="8" Height="32">
				<Label Class="app-title" Slot.VAlign="Center" Wrap="false" Text="PickPkt" TextAlign="Center" Markdown="true" Selectable="false" TextSize="19">PickPkt</Label>
				<Border Class="node-pill" Padding="12,4" Slot.VAlign="Center">
					<Label Name="Node-id" Class="muted-label" TextSize="13"></Label>
				</Border>
				<Spacer Slot.Fill="1"/>
				<Button Slot.VAlign="Center" Text="INSERT" Name="InsertButton" Class="insert-action" OnClicked="chunk.InsertButton"/>
				<Button Slot.VAlign="Center" Text="RAW" Name="InsertModeButton" Class="mode-toggle" OnClicked="chunk.InsertModeButton"/>
			</HBox>
		</Border>

		<Splitter Slot.HAlign="Fill" Slot.VAlign="Fill" Slot.Fill="1" MinPaneSize="320">
			<!-- Local pane -->
			<VBox Slot.Fill="0.5" Spacing="0">
				<Border Class="local-header" Padding="16,8">
					<HBox Spacing="8" Height="32">
						<Border Class="section-chip" Padding="12,6" Slot.VAlign="Center">
							<Label Class="section-label" TextSize="14" Wrap="false" Slot.VAlign="Center">Local</Label>
						</Border>
						<Spacer Slot.Fill="1"/>
						<Button Slot.VAlign="Center" Height="32" Style="Primary" OnClicked="editor.save">Save</Button>
					</HBox>
				</Border>
				<Border Class="local-pathbar" Padding="16,4">
					<HBox Spacing="4" Height="24">
						<Label TextSize="14" Class="local-accent" Name="Local_FolderName" Markdown="true" Wrap="false" Slot.VAlign="Center">**src** /</Label>
						<Label TextSize="14" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="LocalCurrentFile">sync.cpp</Label>
					</HBox>
				</Border>
				<Border Class="pane-surface" Slot.Fill="1" CornerRadius="8,8,0,0" Clip="true" Padding="0">
					<HBox Spacing="0">
						<TreeView Slot.Fill="0.3" Name="local_file_explorer" Class="local-tree"/>
						<TextEditor Name="local_code" Language="C++" LineNumbers="true" TextSize="13" Slot.Fill="1" Class="local-editor"/>
					</HBox>
				</Border>
			</VBox>
			<!-- Peer pane -->
			<VBox Slot.Fill="0.5" Spacing="0">
				<Border Class="peer-header" Padding="16,8">
					<HBox Spacing="8" Height="32">
						<Border Class="section-chip" Padding="12,6" Slot.VAlign="Center">
							<Label Class="section-label" TextSize="14" Wrap="false" Slot.VAlign="Center">Peers</Label>
						</Border>
						<HBox Name="peer-buttons-container" Spacing="8" Slot.VAlign="Center">
						</HBox>
						<Spacer Slot.Fill="1"/>
						<Border Class="readonly-chip" Padding="12,6" Slot.VAlign="Center">
							<Label Class="chip-label" TextSize="12" Wrap="false">🔒 Read-only</Label>
						</Border>
					</HBox>
				</Border>
				<Border Class="peer-pathbar" Padding="16,4">
					<HBox Spacing="4" Height="24">
						<Label TextSize="14" Class="peer-accent" Markdown="true" Wrap="false" Slot.VAlign="Center" Name="Parent_PeerPath"></Label>
						<Label TextSize="14" Class="peer-accent" Wrap="false" Slot.VAlign="Center" Name="PeerPath">/</Label>
						<Label TextSize="14" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="PeerCurrentFile"></Label>
					</HBox>
				</Border>
				<Border Class="pane-surface" Slot.Fill="1" CornerRadius="8,8,0,0" Clip="true" Padding="0">
					<HBox Spacing="0">
						<TreeView Slot.Fill="0.3" Name="peer_file_explorer" Class="peer-tree"/>
						<TextEditor Name="peer_code" Language="C++" LineNumbers="true" ReadOnly="true" TextSize="13" Slot.Fill="1" Class="peer-editor"/>
					</HBox>
				</Border>
			</VBox>

		</Splitter>
	</VBox>
</Window>
)XML"};

std::string theme_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Theme Name="pickpkt-dark" Base="Dark" Dark="true" Accent="#956750" CornerRadius="8">
    <Colors
        Window="#0C0B0D" Panel="#211E23" Border="#26222A"
        Text="#E9E5E8" TextDisabled="#6E6870" TextPlaceholder="#6E6870"
        Accent="#956750" AccentHovered="#AB7B63" AccentPressed="#7E5744" AccentText="#FFF8F6"
        Control="#201D22" ControlHovered="#29252C" ControlPressed="#332E36" ControlBorder="#312C35"
        Input="#0F0E11" Focus="#AB7B63" Selection="#41312A" RowHovered="#242128"
        Track="#0F0E11" Handle="#37323B" HandleHovered="#4A444E"
        Separator="#26222A" Header="#0C0B0D" HeaderHovered="#201D22" TabActive="#201D22"
        Popup="#211E23" PopupBorder="#312C35" Shadow="#000000B3"
        Tooltip="#29252C" TooltipText="#F4F0F2" Switch="#956750"
        Success="#86B397" Warning="#D6B070" Danger="#E5736F" Link="#94AACB"
        Code="#1B191D" SearchMatch="#4A3B1C" SearchCurrent="#6B5224"
    />

    <Metrics CornerRadius="8" BorderWidth="1" ControlHeight="32" FontSize="14"
             PaddingX="12" PaddingY="8" Spacing="8" RowHeight="28" Indent="16"
             ScrollbarSize="10" SplitterSize="8" CheckSize="16" SliderHandleSize="16"
             PopupRadius="10"/>

    <Syntax
        Keyword="#8CA9DD" String="#94C8A2" Number="#E58A94" Comment="#7C7780"
        Function="#E0C080" Type="#6FC3B6" Punctuation="#C9C3C8" Directive="#8CA9DD"
        Tag="#8CA9DD" Attribute="#E0C080" Heading="#D1AF9F" Strong="#E9E5E8"
        Emphasis="#C9C3C8" Link="#94AACB"
    />

    <Style Widget="Border" Class="top-navbar"     Panel="#0C0B0D" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="status-bar"     Panel="#0C0B0D" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="breadcrumb-bar" Panel="#0C0B0D" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="local-header"   Panel="#0C0B0D" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="peer-header"    Panel="#0C0B0D" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="local-pathbar"  Panel="#121114" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="peer-pathbar"   Panel="#121114" Border="#26222A" CornerRadius="0"/>
    <Style Widget="Border" Class="node-pill"      Panel="#1B191D" Border="#2A262C" CornerRadius="12"/>

    <Style Widget="Border" Class="section-chip"  Panel="#1B191D" Border="#2A262C" CornerRadius="13"/>
    <Style Widget="Label"  Class="section-label" Text="#8F8990" FontSize="12"/>
    <Style Widget="Border" Class="readonly-chip" Panel="#1B191D" Border="#2A262C" CornerRadius="13"/>
    <Style Widget="Label"  Class="chip-label"    Text="#8F8990"/>

    <Style Widget="Label" Class="badge-you"     Panel="#30221D" Text="#D1AF9F" CornerRadius="6"/>
    <Style Widget="Label" Class="badge-peers"   Panel="#201D22" Text="#A9A2A8" CornerRadius="6"/>
    <Style Widget="Label" Class="badge-new"     Panel="#201D22" Text="#E9E5E8" CornerRadius="6"/>
    <Style Widget="Label" Class="badge-differs" Panel="#2E2717" Text="#D6B070" CornerRadius="6"/>

    <Style Widget="Button" Class="peer-pill"
           Control="#1D1A1F" ControlHovered="#26222A" ControlPressed="#17151A"
           ControlBorder="#2F2A33" Text="#D2CCD1" CornerRadius="16"/>
    <Style Widget="Button" Class="peer-pill-selected"
           Control="#956750" ControlHovered="#AB7B63" ControlPressed="#7E5744"
           ControlBorder="#956750" Text="#FFF8F6" CornerRadius="16"/>
    <Style Widget="Button" Class="peer-pill-offline"
           Control="#00000000" ControlHovered="#151316" ControlPressed="#1A181C"
           ControlBorder="#2F2A33" Text="#77717A" CornerRadius="16"/>

    <Style Widget="Label" Class="status-online"  Text="#86B397"/>
    <Style Widget="Label" Class="status-offline" Text="#77717A"/>

    <Style Widget="Border" Class="pane-surface" Panel="#1B191D" Border="#2E2A32" CornerRadius="0"/>

    <Style Widget="TreeView" Class="local-tree"
           Panel="#00000000" Input="#00000000" Text="#C9C3C8" Border="#00000000"
           Selection="#30221D" RowHovered="#242128" Accent="#D1AF9F" CornerRadius="8"/>
    <Style Widget="TreeView" Class="peer-tree"
           Panel="#00000000" Input="#00000000" Text="#C9C3C8" Border="#00000000"
           Selection="#232D40" RowHovered="#242128" Accent="#94AACB" CornerRadius="8"/>

    <Style Widget="TextEditor" Class="local-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E9E5E8" Border="#00000000"
           Selection="#41312A" Focus="#AB7B63" Accent="#E7CDC0" CornerRadius="8"/>
    <Style Widget="TextEditor" Class="peer-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E9E5E8" Border="#00000000"
           Selection="#26324A" Focus="#00000000" Accent="#E7CDC0" CornerRadius="8"/>



    <Style Widget="Label" Class="local-accent"  Text="#D1AF9F"/>
    <Style Widget="Label" Class="peer-accent"   Text="#94AACB"/>
    <Style Widget="Label" Class="muted-label"   Text="#8F8990"/>
    <Style Widget="Label" Class="normal-label"  Text="#E9E5E8"/>
    <Style Widget="Label" Class="app-title"     Text="#F4F0F2"/>
    <Style Widget="Label" Class="line-number"   Text="#6A646C"/>

    <Style Widget="Button" Class="insert-action"
           Accent="#956750" AccentHovered="#AB7B63" AccentPressed="#7E5744"
           AccentText="#FFF8F6" CornerRadius="8"/>
    <Style Widget="Button" Class="mint-button"
           Control="#30221D" ControlHovered="#41312A" ControlPressed="#251B17"
           ControlBorder="#674537" Text="#D1AF9F" CornerRadius="8"/>
    <Style Widget="Button" Class="move-to-cursor"
           Control="#EADBCF" ControlHovered="#F5EAE0" ControlPressed="#D8C8BB"
           ControlBorder="#EADBCF" Text="#1E1410" CornerRadius="8"/>
    <Style Widget="Button" Class="mode-toggle"
           Control="#201D22" ControlHovered="#29252C" ControlPressed="#17141A"
           ControlBorder="#312C35" Text="#D8D2D5" CornerRadius="8"/>
    <Style Widget="Button" Class="cancel-action"
           Control="#00000000" ControlHovered="#201D22" ControlPressed="#29252C"
           ControlBorder="#00000000" Text="#8F8990" CornerRadius="8"/>

    <Style Widget="Label" Class="kbd-hint" Panel="#1B191D" Text="#A9A2A8" CornerRadius="6"/>

    <Style Widget="Button"     CornerRadius="8"/>
    <Style Widget="TextInput"  CornerRadius="8" Input="#0F0E11" Border="#26222A"/>
    <Style Widget="TreeView"   Panel="#1B191D" Input="#1B191D" Border="#2E2A32" Selection="#30221D" RowHovered="#242128" CornerRadius="0"/>
    <Style Widget="TextEditor" Panel="#1B191D" Input="#1B191D" Code="#1B191D" Border="#2E2A32" Selection="#41312A" CornerRadius="0"/>

</Theme>
)XML"};
