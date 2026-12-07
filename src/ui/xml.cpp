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
			</HBox>
		</Border>

		<Splitter Slot.HAlign="Fill" Slot.VAlign="Fill" Slot.Fill="1" MinPaneSize="320">
			<VBox Slot.Fill="0.5" Spacing="0">
				<Border Class="local-header" Slot.Padding="14,0,7,0" BorderWidth="1" CornerRadius="14" Padding="12,10">
					<HBox Spacing="8" Height="34">
						<Border Class="section-chip local-chip" Padding="16,7" Slot.VAlign="Center">
							<Label Class="section-label local-label" TextSize="15" Wrap="false" Slot.VAlign="Center" Font="fonts/JetBrains-Bold.ttf">&#xF109;  Local</Label>
						</Border>
						<Spacer Slot.Fill="1"/>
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
    <Style Widget="Button" Class="save-action" CornerRadius="17"/>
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
