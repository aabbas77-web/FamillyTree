object FormTree: TFormTree
  Left = 257
  Top = 125
  Width = 544
  Height = 375
  Caption = 'Tree'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  WindowState = wsMaximized
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  OnKeyDown = FormKeyDown
  PixelsPerInch = 96
  TextHeight = 13
  object PanelDisplay: TPanel
    Left = 0
    Top = 0
    Width = 536
    Height = 41
    Align = alTop
    TabOrder = 0
    object LabelFont: TLabel
      Left = 96
      Top = 9
      Width = 15
      Height = 18
      Cursor = crHandPoint
      Caption = '«·Œÿ'
      Font.Charset = ARABIC_CHARSET
      Font.Color = clYellow
      Font.Height = -12
      Font.Name = 'Traditional Arabic'
      Font.Style = []
      ParentFont = False
      Transparent = True
      OnClick = LabelFontClick
    end
    object Button1: TButton
      Left = 8
      Top = 8
      Width = 75
      Height = 25
      Caption = 'Build'
      TabOrder = 0
      OnClick = Button1Click
      OnKeyDown = FormKeyDown
    end
    object Button2: TButton
      Left = 448
      Top = 8
      Width = 75
      Height = 25
      Caption = 'EMF'
      TabOrder = 1
      OnClick = Button2Click
    end
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 329
    Width = 536
    Height = 19
    Panels = <>
    SimplePanel = False
  end
  object ScrollBox: TScrollBox
    Left = 0
    Top = 41
    Width = 536
    Height = 288
    Align = alClient
    TabOrder = 2
    object Image: TImage
      Left = 0
      Top = 0
      Width = 800
      Height = 600
      AutoSize = True
    end
    object ImageBrush: TImage
      Left = 156
      Top = 52
      Width = 8
      Height = 8
      AutoSize = True
      Picture.Data = {
        07544269746D6170F6000000424DF60000000000000036000000280000000800
        0000080000000100180000000000C00000000000000000000000000000000000
        000032466B4557784C5D7E4154761E335C16284916294A0D172A192D52233860
        35486D3C4F722A3F651A3058192D5246587920365E21375F2A3F6533476B4456
        78293E641C325B506180394C6F35486D32466B374A6E4F60801B305933476B50
        61803B4E7148597A5A6A8774819A5767852D4167405275495B7C495B7C62718D
        77849D7C89A1495A7B2F436843557747597A53648362718D5A6A874154761E33
        5C20365E4B5D7D48597A30446A4B5D7D33476B1F345D15274717294C3F517452
        6382}
      Visible = False
    end
  end
  object FontDialog: TFontDialog
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    MinFontSize = 0
    MaxFontSize = 0
    Left = 226
    Top = 155
  end
  object SavePictureDialog: TSavePictureDialog
    DefaultExt = 'emf'
    Filter = 'Enhanced Metafiles (*.emf)|*.emf'
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 254
    Top = 155
  end
end
