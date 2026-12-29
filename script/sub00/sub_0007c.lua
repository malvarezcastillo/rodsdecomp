do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0007c.msg")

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
  local1.Z = local1.Z + -0.25 + 0.5 + 0.5
  DispExtraCharacter(false)
  local1.SHERRY = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.SHERRY, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("シェリー ", "Sherry　", "Sherry　", local1.SHERRY)
  local2, local3, local4 = GetUnitPos(local1.SHERRY)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.SHERRY, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SHERRY)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.SHERRY, 0, 96, true)
  WaitTime(0.5)
  EndEmotion(local1.SHERRY)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.3)
  StartAutoEmotion(local1.SHERRY, 22, 1.5)
  SetMes(3)
  WaitTime(0.5)
  local1.ITEM_TYPE = 11
  local1.INDEX = 18
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(5)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
  else
    SetMes(6)
    WaitTime(0.5)
    OnGameFlag(472)
  end
  local1.index1 = 2
  local1.num1 = 5
  SubItem(1, local1.index1, local1.num1)
  local1.index2 = 3
  local1.num2 = 5
  SubItem(1, local1.index2, local1.num2)
  local1.index3 = 17
  local1.num3 = 1
  SubItem(1, local1.index3, local1.num3)
  local1.index4 = 28
  local1.num4 = 1
  SubItem(1, local1.index4, local1.num4)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.SHERRY)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(432)
  UpdateOrderAble(0)
  ChangeMapDefaultPos(82, 0, 0)
  if CheckGameFlag(472) == true then
    ChangeScript("/script/quest/bar_11.lbn")
    return
  else
    ChangeScript("/script/quest/bar_06.lbn")
    return
  end
end
