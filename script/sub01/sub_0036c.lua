do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0036c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 57
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.JORUND = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.JORUND, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヨルンド ", "Yolanda　", "Yolanda　", local1.JORUND)
  local2, local3, local4 = GetUnitPos(local1.JORUND)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.JORUND, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.JORUND)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.JORUND, 10)
  WaitTime(1)
  EndEmotion(local1.JORUND)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 19, 1)
  PlaySe(52)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local1.ITEM_TYPE = 1
  local1.INDEX = 20
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    MoveUnit(local1.JORUND, -1, 0, -0.2, true)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(15)
    WaitTime(0.5)
    StartAutoEmotion(0, 10, 1)
    SetMes(13)
    WaitTime(0.5)
    SetMes(14)
    WaitTime(0.5)
  else
    DPRINT("NO ITEM")
    SetMes(16)
    WaitTime(0.5)
    OnGameFlag(475)
  end
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.JORUND)
  StopBgm(60)
  WaitFrame(30)
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(757)
  UpdateOrderAble(2)
  ChangeMapDefaultPos(47, 0, 0)
  if CheckGameFlag(475) == true then
    ChangeScript("/script/quest/bar_11.lbn")
    return
  else
    ChangeScript("/script/quest/bar_06.lbn")
    return
  end
end
