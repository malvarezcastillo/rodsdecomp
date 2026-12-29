do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0014g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1011-1025
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 3
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.LILY = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.LILY, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リリー ", "Lily　", "Lily　", local1.LILY)
  local2, local3, local4 = GetUnitPos(local1.LILY)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.LILY, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.LILY)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.4)
  StartAutoEmotion(local1.LILY, 14, 1)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.4)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.4)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.4)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.4)
  StartEmotion(local1.LILY, 0, 96, true)
  WaitTime(0.5)
  EndEmotion(local1.LILY)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.4)
  AddMoney(1000)
  PlaySe(32, 127)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.4)
  local1.ITEM_TYPE = 14
  local1.INDEX = 43
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(10)
    WaitTime(0.5)
    WaitTime(0.4)
    SetMes(6)
    WaitTime(0.5)
    WaitTime(0.4)
    SetMes(7)
    WaitTime(0.5)
    WaitTime(0.4)
    SetMes(8)
    WaitTime(0.5)
  else
    SetMes(11)
    WaitTime(0.5)
    OnGameFlag(474)
  end
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LILY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(514)
  UpdateOrderAble(1)
  ChangeMapDefaultPos(42, 0, 0)
  if CheckGameFlag(474) == true then
    ChangeScript("/script/quest/bar_11.lbn")
    return
  else
    ChangeScript("/script/quest/bar_06.lbn")
    return
  end
end
