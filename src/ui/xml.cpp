#include <string>

std::string ui_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Window Title="pickpkt" Width="1450" Height="850" MinWidth="1050" Theme="theme.xml">
	<VBox Spacing="0">
		<Border Class="top-navbar" Slot.Padding="14,12,14,6" BorderWidth="1" CornerRadius="14" Padding="20,0">
			<HBox Spacing="14" Height="52">
				<HBox Spacing="0" Slot.VAlign="Center">
					<Label Class="app-title" Wrap="false" Selectable="false" TextSize="18" Font="fonts/JetBrains-Bold.ttf">Pick</Label>
					<Label Class="brand-clay" Wrap="false" Selectable="false" TextSize="18"  Font="fonts/JetBrains-Bold.ttf">Pkt</Label>
				</HBox>
				<Border Class="node-pill" Padding="14,6" Slot.VAlign="Center">
					<HBox Spacing="10">
						<Label Class="muted-label" TextSize="12" Wrap="false" Slot.VAlign="Center">&#xF0E8;</Label>
						<Label Name="Node-id" Class="muted-label local-accent" TextSize="13" Wrap="false" Slot.VAlign="Center"></Label>
					</HBox>
				</Border>

				<Spacer Slot.Fill="1"/>

				<Button Slot.VAlign="Center" Height="34" Style="Primary" Text="&#xF149; Insert" Name="InsertButton" Class="insert-action" OnClicked="chunk.InsertButton"/>

				<Spacer Slot.Fill="1"/>

				<Border Class="peer-count-pill" BorderWidth="1" Padding="14,6" Slot.VAlign="Center">
					<HBox Spacing="8">
						<Label Class="peer-count-icon" TextSize="14" Wrap="false" Selectable="false" Slot.VAlign="Center">&#xf1e0;</Label>
						<Label Name="PeerCount" Class="normal-label" TextSize="13" Wrap="false" Selectable="false" Slot.VAlign="Center">0</Label>
					</HBox>
				</Border>

				<Button Slot.VAlign="Center" Height="34" Text="&#xF121;  Raw" Name="InsertModeButton" Class="mode-toggle" OnClicked="chunk.InsertModeButton"/>

				<Button Slot.VAlign="Center" Width="34" Height="34" Text="&#xF042;" Name="ThemeButton" Class="theme-toggle" OnClicked="chunk.ThemeButton"/>
			</HBox>
		</Border>

		<Splitter Slot.HAlign="Fill" Slot.VAlign="Fill" Slot.Fill="1" MinPaneSize="320">
			<VBox Slot.Fill="0.5" Spacing="0">
				<Border Class="local-header" Slot.Padding="14,0,7,0" BorderWidth="1" CornerRadius="14" Padding="12,10">
					<HBox Spacing="8" Height="34">
						<Border Class="section-chip local-chip" Padding="16,7" Slot.VAlign="Center">
							<Label Class="section-label local-label" TextSize="15" Wrap="false" Slot.VAlign="Center" Font="fonts/JetBrains-Bold.ttf">&#xF109;  Local</Label>
						</Border>
						<TextInput Name="NewFileInput" Slot.VAlign="Center" Width="225" Height="34" Visibility="Collapsed" Placeholder="New file name, then Enter" OnCommitted="file.create"/>
						<Spacer Slot.Fill="1"/>
						<Button Slot.VAlign="Center" Height="34" Class="new-action" Name="NewFileButton" OnClicked="file.new">&#xF067; New</Button>
						<Button Slot.VAlign="Center" Height="34" Style="Primary" Class="save-action" OnClicked="editor.save">&#xF0C7; Save</Button>
					</HBox>
				</Border>
				<HBox Slot.Fill="1" Spacing="10" Slot.Padding="14,8,7,14">
					<Border Class="tree-rail local-card" BorderWidth="1" Slot.Fill="0.3" CornerRadius="14" Clip="true" Padding="6,8">
						<TreeView Name="local_file_explorer" Class="local-tree"/>
					</Border>
					<Border Class="pane-surface local-card" BorderWidth="1" Slot.Fill="1" CornerRadius="14" Clip="true" Padding="0">
						<VBox Spacing="0">
							<Border Class="local-pathbar" Padding="16,9">
								<HBox Spacing="0" Height="22">
									<Label TextSize="13" Class="local-accent" Name="Local_FolderName" Wrap="false" Slot.VAlign="Center" Font="fonts/JetBrains-Bold.ttf"></Label>
									<Label TextSize="13" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="LocalCurrentFile"></Label>
								</HBox>
							</Border>
							<Border Class="path-divider" Height="1"/>
							<TextEditor Name="local_code" Language="C++" LineNumbers="true" TextSize="15" Slot.Fill="1" Slot.Padding="4,4,4,4" Class="local-editor"/>
						</VBox>
					</Border>
				</HBox>
			</VBox>

			<VBox Slot.Fill="0.5" Spacing="0">
				<Border Class="peer-header" Slot.Padding="7,0,14,0" BorderWidth="1" CornerRadius="14" Padding="12,10">
					<HBox Spacing="8" Height="34">
						<Border Class="section-chip peer-chip" Padding="16,7" Slot.VAlign="Center">
							<Label Class="section-label peer-label" TextSize="15" Wrap="false" Slot.VAlign="Center" Font="fonts/JetBrains-Bold.ttf">&#xF0C0;  Peers</Label>
						</Border>
						<HBox Name="peer-buttons-container" Spacing="8" Slot.VAlign="Center">
						</HBox>
						<Spacer Slot.Fill="1"/>
						<Border Class="readonly-chip" BorderWidth="1" Padding="14,7" Slot.VAlign="Center">
							<Label Class="chip-label" TextSize="14" Wrap="false">&#xF023; Read-only</Label>
						</Border>
					</HBox>
				</Border>
				<HBox Slot.Fill="1" Spacing="10" Slot.Padding="7,8,14,14">
					<Border Class="tree-rail peer-card" BorderWidth="1" Slot.Fill="0.3" CornerRadius="14" Clip="true" Padding="6,8">
						<TreeView Name="peer_file_explorer" Class="peer-tree"/>
					</Border>
					<Border Class="pane-surface peer-card" BorderWidth="1" Slot.Fill="1" CornerRadius="14" Clip="true" Padding="0">
						<VBox Spacing="0">
							<Border Class="peer-pathbar" Padding="16,9">
								<HBox Spacing="0" Height="22">
									<Label TextSize="13" Class="peer-accent" Markdown="true" Wrap="false" Slot.VAlign="Center" Name="Parent_PeerPath"></Label>
									<Label TextSize="13" Class="peer-accent" Wrap="false" Slot.VAlign="Center" Name="PeerPath" Font="fonts/JetBrains-Bold.ttf"></Label>
									<Label TextSize="13" Class="normal-label" Wrap="false" Slot.VAlign="Center" Name="PeerCurrentFile"></Label>
								</HBox>
							</Border>
							<Border Class="path-divider" Height="1"/>
							<TextEditor Name="peer_code" Language="C++" LineNumbers="true" ReadOnly="true" TextSize="15" Slot.Fill="1" Slot.Padding="4,4,4,4" Class="peer-editor"/>
						</VBox>
					</Border>
				</HBox>
			</VBox>

		</Splitter>
	</VBox>
</Window>
)XML"};

std::string theme_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Theme Name="pickpkt-dark" Base="Dark" Dark="true" Accent="#96B29A" CornerRadius="8" Font="fonts/JetBrains.ttf">
    <Colors
        Window="#191919" Panel="#1F2022" Border="#2B2C2E"
        Text="#E8E8E8" TextDisabled="#6B6B6B" TextPlaceholder="#888888"
        Accent="#96B29A" AccentHovered="#A8C2AC" AccentPressed="#82A087" AccentText="#14201A"
        Control="#303030" ControlHovered="#3A3A3A" ControlPressed="#2A2A2A" ControlBorder="#303030"
        Input="#262626" Focus="#A8C2AC" Selection="#2F4036" RowHovered="#232425"
        Track="#141414" Handle="#3A3A3A" HandleHovered="#505050"
        Separator="#2B2C2E" Header="#1F2022" HeaderHovered="#232425" TabActive="#232425"
        Popup="#222325" PopupBorder="#303030" Shadow="#000000A0"
        Tooltip="#303030" TooltipText="#F4F4F4" Switch="#96B29A"
        Success="#96B29A" Warning="#E3B04B" Danger="#E5584F" Link="#9AA7C0"
        Code="#141414" SearchMatch="#4A3B1C" SearchCurrent="#6B5224"
    />

    <Metrics CornerRadius="8" BorderWidth="1" ControlHeight="32" FontSize="14"
             PaddingX="12" PaddingY="8" Spacing="8" RowHeight="28" Indent="16"
             ScrollbarSize="10" SplitterSize="6" CheckSize="16" SliderHandleSize="16"
             PopupRadius="10"/>

    <Syntax
        Keyword="#7AA2F7" String="#9BC995" Number="#D9A66A" Comment="#6E6E6E"
        Function="#D7BA7D" Type="#56B6C2" Punctuation="#A5A5A5" Directive="#8FB4F5"
        Tag="#7AA2F7" Attribute="#D7BA7D" Heading="#E8E8E8" Strong="#E8E8E8"
        Emphasis="#A5A5A5" Link="#9AA7C0"
    />

    <Style Widget="Border" Class="top-navbar"     Panel="#1F2022" Border="#2B2C2E" CornerRadius="14"/>
    <Style Widget="Border" Class="local-header"   Panel="#1F2022" Border="#2B2C2E" CornerRadius="14"/>
    <Style Widget="Border" Class="peer-header"    Panel="#1F2022" Border="#2B2C2E" CornerRadius="14"/>
    <Style Widget="Border" Class="local-pathbar"  Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="peer-pathbar"   Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="path-divider"   Panel="#2B2C2E" Border="#2B2C2E" CornerRadius="0"/>

    <Style Widget="Border" Class="node-pill"     Panel="#26292A" Border="#26292A" CornerRadius="16"/>
    <Style Widget="Border" Class="section-chip"  Panel="#262626" Border="#262626" CornerRadius="16"/>
    <Style Widget="Border" Class="local-chip"    Panel="#212D25" Border="#212D25" CornerRadius="16"/>
    <Style Widget="Border" Class="peer-chip"     Panel="#1F2635" Border="#1F2635" CornerRadius="16"/>

    <Style Widget="Border" Class="peer-count-pill" Panel="#00000000" Border="#3A3A3A" CornerRadius="16"/>
    <Style Widget="Label"  Class="peer-count-icon" Text="#8A97B0"/>
    <Style Widget="Border" Class="readonly-chip" Panel="#00000000" Border="#3A4357" CornerRadius="16"/>
    <Style Widget="Label"  Class="section-label" Text="#E8E8E8" FontSize="13"/>
    <Style Widget="Label"  Class="local-label"   Text="#9DB8A1"/>
    <Style Widget="Label"  Class="peer-label"    Text="#8A97B0"/>
    <Style Widget="Label"  Class="chip-label"    Text="#7F8CA6"/>
    <Style Widget="Label"  Class="brand-clay"    Text="#D49A85"/>

    <Style Widget="Border" Class="tree-rail"    Panel="#1F2022" Border="#262626" CornerRadius="14"/>
    <Style Widget="Border" Class="pane-surface" Panel="#141414" Border="#222222" CornerRadius="14"/>

    <Style Widget="Border" Class="local-card" Border="#2B2C2E"/>
    <Style Widget="Border" Class="peer-card"  Border="#28303F"/>

    <Style Widget="TreeView" Class="local-tree"
           Panel="#00000000" Input="#00000000" Text="#CFCFCF" Border="#00000000"
           Selection="#243228" RowHovered="#262829" Accent="#9DB8A1" Focus="#00000000" CornerRadius="8"/>
    <Style Widget="TreeView" Class="peer-tree"
           Panel="#00000000" Input="#00000000" Text="#CFCFCF" Border="#00000000"
           Selection="#232C3E" RowHovered="#262829" Accent="#8A97B0" Focus="#00000000" CornerRadius="8"/>

    <Style Widget="TreeView"   Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TextEditor" Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TreeView"   Focus="#00000000"/>
    <Style Widget="TextEditor" Focus="#00000000"/>

    <Style Widget="TextEditor" Class="local-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E8E8E8" Border="#00000000"
           Selection="#2F4036" Focus="#00000000" Accent="#E8E8E8" CornerRadius="8"/>
    <Style Widget="TextEditor" Class="peer-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E8E8E8" Border="#00000000"
           Selection="#2C374D" Focus="#00000000" Accent="#E8E8E8" CornerRadius="8"/>

    <Style Widget="Label" Class="local-accent" Text="#9DB8A1"/>
    <Style Widget="Label" Class="peer-accent"   Text="#9AA7C0"/>
    <Style Widget="Label" Class="muted-label"   Text="#8E9193"/>
    <Style Widget="Label" Class="normal-label"  Text="#E8E8E8"/>
    <Style Widget="Label" Class="app-title"     Text="#F4F4F4"/>

    <Style Widget="Button" Class="insert-action"
           Control="#33231E" ControlHovered="#402B24" ControlPressed="#2A1D19"
           ControlBorder="#33231E" Text="#D49A85" CornerRadius="17"/>
    <Style Widget="Button" Class="mode-toggle"
           Control="#33231E" ControlHovered="#402B24" ControlPressed="#2A1D19"
           ControlBorder="#33231E" Text="#D49A85" CornerRadius="17"/>
    <Style Widget="Button" Class="theme-toggle"
           Control="#262626" ControlHovered="#303030" ControlPressed="#1F1F1F"
           ControlBorder="#262626" Text="#E8E8E8" CornerRadius="17"/>
    <Style Widget="Button" Class="save-action" CornerRadius="17"/>
    <Style Widget="Button" Class="new-action"
           Control="#212D25" ControlHovered="#293A2E" ControlPressed="#1A241E"
           ControlBorder="#212D25" Text="#9DB8A1" CornerRadius="17"/>
    <Style Widget="Button" Class="mint-button"
           Control="#212D25" ControlHovered="#293A2E" ControlPressed="#1A241E"
           ControlBorder="#212D25" Text="#9DB8A1" CornerRadius="8"/>

    <Style Widget="Splitter"
           Accent="#00000000" AccentHovered="#96B29A80" AccentPressed="#96B29A"
           Focus="#00000000"/>

    <Style Widget="Button"     CornerRadius="8"/>
    <Style Widget="TextInput"  CornerRadius="8" Input="#262626" Border="#262626"/>
    <Style Widget="TreeView"   Panel="#1F2022" Input="#1F2022" Border="#262626" Selection="#243228" RowHovered="#262829" CornerRadius="0"/>
    <Style Widget="TextEditor" Panel="#141414" Input="#141414" Code="#141414" Border="#222222" Selection="#2F4036" CornerRadius="0"/>

</Theme>
)XML"};

std::string theme_light_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Theme Name="pickpkt-light" Base="Light" Dark="false" Accent="#587A60" CornerRadius="8" Font="fonts/JetBrains.ttf">
    <Colors
        Window="#E5E5E5" Panel="#F7F7F7" Border="#D4D4D4"
        Text="#1F1F1F" TextDisabled="#8A8A8A" TextPlaceholder="#8A8A8A"
        Accent="#587A60" AccentHovered="#668A6E" AccentPressed="#4B6B52" AccentText="#FFFFFF"
        Control="#E8E8E8" ControlHovered="#DEDEDE" ControlPressed="#D4D4D4" ControlBorder="#D4D4D4"
        Input="#FCFCFC" Focus="#668A6E" Selection="#CFE0D2" RowHovered="#E9E9E9"
        Track="#E5E5E5" Handle="#C8C8C8" HandleHovered="#B0B0B0"
        Separator="#D4D4D4" Header="#F7F7F7" HeaderHovered="#E9E9E9" TabActive="#DEDEDE"
        Popup="#FCFCFC" PopupBorder="#D4D4D4" Shadow="#00000030"
        Tooltip="#1F1F1F" TooltipText="#F4F4F4" Switch="#587A60"
        Success="#587A60" Warning="#B8872C" Danger="#C0453D" Link="#55708F"
        Code="#FCFCFC" SearchMatch="#F0DFA8" SearchCurrent="#E3C76E"
    />

    <Metrics CornerRadius="8" BorderWidth="1" ControlHeight="32" FontSize="14"
             PaddingX="12" PaddingY="8" Spacing="8" RowHeight="28" Indent="16"
             ScrollbarSize="10" SplitterSize="6" CheckSize="16" SliderHandleSize="16"
             PopupRadius="10"/>

    <Syntax
        Keyword="#55708F" String="#587A60" Number="#B0694F" Comment="#9A9A9A"
        Function="#8A6D2F" Type="#3F7F86" Punctuation="#5C5C5C" Directive="#46607F"
        Tag="#55708F" Attribute="#8A6D2F" Heading="#1F1F1F" Strong="#1F1F1F"
        Emphasis="#5C5C5C" Link="#55708F"
    />

    <Style Widget="Border" Class="top-navbar"     Panel="#F7F7F7" Border="#D4D4D4" CornerRadius="14"/>
    <Style Widget="Border" Class="local-header"   Panel="#F7F7F7" Border="#D4D4D4" CornerRadius="14"/>
    <Style Widget="Border" Class="peer-header"    Panel="#F7F7F7" Border="#D4D4D4" CornerRadius="14"/>
    <Style Widget="Border" Class="local-pathbar"  Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="peer-pathbar"   Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="path-divider"   Panel="#DADADA" Border="#DADADA" CornerRadius="0"/>

    <Style Widget="Border" Class="node-pill"     Panel="#E8E8E8" Border="#E8E8E8" CornerRadius="16"/>
    <Style Widget="Border" Class="section-chip"  Panel="#E8E8E8" Border="#E8E8E8" CornerRadius="16"/>
    <Style Widget="Border" Class="local-chip"    Panel="#DFEADF" Border="#DFEADF" CornerRadius="16"/>
    <Style Widget="Border" Class="peer-chip"     Panel="#DDE5EE" Border="#DDE5EE" CornerRadius="16"/>

    <Style Widget="Border" Class="peer-count-pill" Panel="#E8E8E8" Border="#D4D4D4" CornerRadius="16"/>
    <Style Widget="Label"  Class="peer-count-icon" Text="#55708F"/>
    <Style Widget="Border" Class="readonly-chip" Panel="#00000000" Border="#B9C6D6" CornerRadius="16"/>
    <Style Widget="Label"  Class="section-label" Text="#1F1F1F" FontSize="13"/>
    <Style Widget="Label"  Class="local-label"   Text="#3F6148"/>
    <Style Widget="Label"  Class="peer-label"    Text="#46607F"/>
    <Style Widget="Label"  Class="chip-label"    Text="#8A8A8A"/>
    <Style Widget="Label"  Class="brand-clay"    Text="#B0694F"/>

    <Style Widget="Border" Class="tree-rail"    Panel="#EFEFEF" Border="#DADADA" CornerRadius="14"/>
    <Style Widget="Border" Class="pane-surface" Panel="#FCFCFC" Border="#DADADA" CornerRadius="14"/>

    <Style Widget="Border" Class="local-card" Border="#DADADA"/>
    <Style Widget="Border" Class="peer-card"  Border="#DADADA"/>

    <Style Widget="TreeView" Class="local-tree"
           Panel="#00000000" Input="#00000000" Text="#5C5C5C" Border="#00000000"
           Selection="#DEDEDE" RowHovered="#E9E9E9" Accent="#587A60" Focus="#00000000" CornerRadius="8"/>
    <Style Widget="TreeView" Class="peer-tree"
           Panel="#00000000" Input="#00000000" Text="#5C5C5C" Border="#00000000"
           Selection="#DEDEDE" RowHovered="#E9E9E9" Accent="#55708F" Focus="#00000000" CornerRadius="8"/>

    <Style Widget="TreeView"   Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TextEditor" Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TreeView"   Focus="#00000000"/>
    <Style Widget="TextEditor" Focus="#00000000"/>

    <Style Widget="TextEditor" Class="local-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#1F1F1F" Border="#00000000"
           Selection="#CFE0D2" Focus="#00000000" Accent="#1F1F1F" CornerRadius="8"/>
    <Style Widget="TextEditor" Class="peer-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#1F1F1F" Border="#00000000"
           Selection="#CFD9E6" Focus="#00000000" Accent="#1F1F1F" CornerRadius="8"/>

    <Style Widget="Label" Class="local-accent" Text="#3F6148"/>
    <Style Widget="Label" Class="peer-accent"   Text="#55708F"/>
    <Style Widget="Label" Class="muted-label"   Text="#5C5C5C"/>
    <Style Widget="Label" Class="normal-label"  Text="#1F1F1F"/>
    <Style Widget="Label" Class="app-title"     Text="#1F1F1F"/>

    <Style Widget="Button" Class="insert-action"
           Control="#F2E0D8" ControlHovered="#EBD1C5" ControlPressed="#E4C4B5"
           ControlBorder="#F2E0D8" Text="#9A553D" CornerRadius="17"/>
    <Style Widget="Button" Class="mode-toggle"
           Control="#F2E0D8" ControlHovered="#EBD1C5" ControlPressed="#E4C4B5"
           ControlBorder="#F2E0D8" Text="#9A553D" CornerRadius="17"/>
    <Style Widget="Button" Class="theme-toggle"
           Control="#E8E8E8" ControlHovered="#DEDEDE" ControlPressed="#D4D4D4"
           ControlBorder="#E8E8E8" Text="#1F1F1F" CornerRadius="17"/>
    <Style Widget="Button" Class="save-action" CornerRadius="17"/>
    <Style Widget="Button" Class="new-action"
           Control="#DFEADF" ControlHovered="#D2E1D4" ControlPressed="#C6D8C9"
           ControlBorder="#DFEADF" Text="#3F6148" CornerRadius="17"/>
    <Style Widget="Button" Class="mint-button"
           Control="#DFEADF" ControlHovered="#D2E1D4" ControlPressed="#C6D8C9"
           ControlBorder="#DFEADF" Text="#3F6148" CornerRadius="8"/>

    <Style Widget="Splitter"
           Accent="#00000000" AccentHovered="#587A6080" AccentPressed="#587A60"
           Focus="#00000000"/>

    <Style Widget="Button"     CornerRadius="8"/>
    <Style Widget="TextInput"  CornerRadius="8" Input="#FCFCFC" Border="#D4D4D4"/>
    <Style Widget="TreeView"   Panel="#EFEFEF" Input="#EFEFEF" Border="#DADADA" Selection="#DEDEDE" RowHovered="#E9E9E9" CornerRadius="0"/>
    <Style Widget="TextEditor" Panel="#FCFCFC" Input="#FCFCFC" Code="#FCFCFC" Border="#DADADA" Selection="#CFE0D2" CornerRadius="0"/>

</Theme>
)XML"};

std::string theme_graphite_xml{R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Theme Name="graphite" Base="Dark" Dark="true" Accent="#8FAE94" CornerRadius="8" Font="fonts/JetBrains.ttf">
    <Colors
        Window="#0D0D0D" Panel="#1A1A1A" Border="#2A2A2A"
        Text="#E8E8E8" TextDisabled="#6B6B6B" TextPlaceholder="#6B6B6B"
        Accent="#8FAE94" AccentHovered="#A8C2AC" AccentPressed="#7A9A80" AccentText="#121A15"
        Control="#222222" ControlHovered="#2C2C2C" ControlPressed="#1A1A1A" ControlBorder="#2A2A2A"
        Input="#1A1A1A" Focus="#A8C2AC" Selection="#2F4036" RowHovered="#1C1C1C"
        Track="#0D0D0D" Handle="#2E2E2E" HandleHovered="#3A3A3A"
        Separator="#2A2A2A" Header="#1A1A1A" HeaderHovered="#1C1C1C" TabActive="#232323"
        Popup="#1A1A1A" PopupBorder="#2A2A2A" Shadow="#000000A0"
        Tooltip="#222222" TooltipText="#E8E8E8" Switch="#8FAE94"
        Success="#8FAE94" Warning="#E3B04B" Danger="#E5584F" Link="#9FB0C7"
        Code="#0A0A0A" SearchMatch="#4A3B1C" SearchCurrent="#6B5224"
    />

    <Metrics CornerRadius="8" BorderWidth="1" ControlHeight="32" FontSize="14"
             PaddingX="12" PaddingY="8" Spacing="8" RowHeight="28" Indent="16"
             ScrollbarSize="10" SplitterSize="6" CheckSize="16" SliderHandleSize="16"
             PopupRadius="10"/>

    <Syntax
        Keyword="#9FB0C7" String="#8FAE94" Number="#C98F78" Comment="#5F5F5F"
        Function="#CDB98A" Type="#8FB5B0" Punctuation="#A0A0A0" Directive="#9FB0C7"
        Tag="#9FB0C7" Attribute="#CDB98A" Heading="#E8E8E8" Strong="#E8E8E8"
        Emphasis="#A0A0A0" Link="#9FB0C7"
    />

    <Style Widget="Border" Class="top-navbar"     Panel="#1A1A1A" Border="#2A2A2A" CornerRadius="14"/>
    <Style Widget="Border" Class="local-header"   Panel="#1A1A1A" Border="#2A2A2A" CornerRadius="14"/>
    <Style Widget="Border" Class="peer-header"    Panel="#1A1A1A" Border="#2A2A2A" CornerRadius="14"/>
    <Style Widget="Border" Class="local-pathbar"  Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="peer-pathbar"   Panel="#00000000" Border="#00000000" CornerRadius="0"/>
    <Style Widget="Border" Class="path-divider"   Panel="#232323" Border="#232323" CornerRadius="0"/>

    <Style Widget="Border" Class="node-pill"     Panel="#222222" Border="#222222" CornerRadius="16"/>
    <Style Widget="Border" Class="section-chip"  Panel="#222222" Border="#222222" CornerRadius="16"/>
    <Style Widget="Border" Class="local-chip"    Panel="#1F2A22" Border="#1F2A22" CornerRadius="16"/>
    <Style Widget="Border" Class="peer-chip"     Panel="#20262F" Border="#20262F" CornerRadius="16"/>

    <Style Widget="Border" Class="peer-count-pill" Panel="#222222" Border="#2A2A2A" CornerRadius="16"/>
    <Style Widget="Label"  Class="peer-count-icon" Text="#9FB0C7"/>
    <Style Widget="Border" Class="readonly-chip" Panel="#00000000" Border="#3A4452" CornerRadius="16"/>
    <Style Widget="Label"  Class="section-label" Text="#E8E8E8" FontSize="13"/>
    <Style Widget="Label"  Class="local-label"   Text="#A8C2AC"/>
    <Style Widget="Label"  Class="peer-label"    Text="#9FB0C7"/>
    <Style Widget="Label"  Class="chip-label"    Text="#6B6B6B"/>
    <Style Widget="Label"  Class="brand-clay"    Text="#C98F78"/>

    <Style Widget="Border" Class="tree-rail"    Panel="#141414" Border="#232323" CornerRadius="14"/>
    <Style Widget="Border" Class="pane-surface" Panel="#0A0A0A" Border="#232323" CornerRadius="14"/>

    <Style Widget="Border" Class="local-card" Border="#232323"/>
    <Style Widget="Border" Class="peer-card"  Border="#232323"/>

    <Style Widget="TreeView" Class="local-tree"
           Panel="#00000000" Input="#00000000" Text="#A0A0A0" Border="#00000000"
           Selection="#232323" RowHovered="#1C1C1C" Accent="#A8C2AC" Focus="#00000000" CornerRadius="8"/>
    <Style Widget="TreeView" Class="peer-tree"
           Panel="#00000000" Input="#00000000" Text="#A0A0A0" Border="#00000000"
           Selection="#232323" RowHovered="#1C1C1C" Accent="#9FB0C7" Focus="#00000000" CornerRadius="8"/>

    <Style Widget="TreeView"   Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TextEditor" Part="Focus" BorderColor="#00000000" BorderWidth="0" Opacity="0"/>
    <Style Widget="TreeView"   Focus="#00000000"/>
    <Style Widget="TextEditor" Focus="#00000000"/>

    <Style Widget="TextEditor" Class="local-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E8E8E8" Border="#00000000"
           Selection="#2F4036" Focus="#00000000" Accent="#E8E8E8" CornerRadius="8"/>
    <Style Widget="TextEditor" Class="peer-editor"
           Panel="#00000000" Input="#00000000" Code="#00000000" Text="#E8E8E8" Border="#00000000"
           Selection="#2C374D" Focus="#00000000" Accent="#E8E8E8" CornerRadius="8"/>

    <Style Widget="Label" Class="local-accent" Text="#A8C2AC"/>
    <Style Widget="Label" Class="peer-accent"   Text="#9FB0C7"/>
    <Style Widget="Label" Class="muted-label"   Text="#A0A0A0"/>
    <Style Widget="Label" Class="normal-label"  Text="#E8E8E8"/>
    <Style Widget="Label" Class="app-title"     Text="#E8E8E8"/>

    <Style Widget="Button" Class="insert-action"
           Control="#2E211C" ControlHovered="#382821" ControlPressed="#251A16"
           ControlBorder="#2E211C" Text="#C98F78" CornerRadius="17"/>
    <Style Widget="Button" Class="mode-toggle"
           Control="#2E211C" ControlHovered="#382821" ControlPressed="#251A16"
           ControlBorder="#2E211C" Text="#C98F78" CornerRadius="17"/>
    <Style Widget="Button" Class="theme-toggle"
           Control="#222222" ControlHovered="#2C2C2C" ControlPressed="#1A1A1A"
           ControlBorder="#222222" Text="#E8E8E8" CornerRadius="17"/>
    <Style Widget="Button" Class="save-action" CornerRadius="17"/>
    <Style Widget="Button" Class="new-action"
           Control="#1F2A22" ControlHovered="#26342A" ControlPressed="#19221C"
           ControlBorder="#1F2A22" Text="#A8C2AC" CornerRadius="17"/>
    <Style Widget="Button" Class="mint-button"
           Control="#1F2A22" ControlHovered="#26342A" ControlPressed="#19221C"
           ControlBorder="#1F2A22" Text="#A8C2AC" CornerRadius="8"/>

    <Style Widget="Splitter"
           Accent="#00000000" AccentHovered="#8FAE9480" AccentPressed="#8FAE94"
           Focus="#00000000"/>

    <Style Widget="Button"     CornerRadius="8"/>
    <Style Widget="TextInput"  CornerRadius="8" Input="#1A1A1A" Border="#2A2A2A"/>
    <Style Widget="TreeView"   Panel="#141414" Input="#141414" Border="#232323" Selection="#232323" RowHovered="#1C1C1C" CornerRadius="0"/>
    <Style Widget="TextEditor" Panel="#0A0A0A" Input="#0A0A0A" Code="#0A0A0A" Border="#232323" Selection="#2F4036" CornerRadius="0"/>

</Theme>
)XML"};
