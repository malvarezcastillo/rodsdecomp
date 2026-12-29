Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0024c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1017-1031
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 12
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X + 0.2
  DispExtraCharacter(false)
  local1.MARCO = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.MARCO, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("マルコ ", "Marco　", "Marco　", local1.MARCO)
  local2, local3, local4 = GetUnitPos(local1.MARCO)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.MARCO, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MARCO)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 34, 1)
  PlaySe(41)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  local1.ITEM_TYPE = 10
  local1.INDEX = 63
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(9)
    WaitTime(0.5)
    StartAutoEmotion(0, 2, 1)
    WaitTime(1)
    SetMes(7)
    WaitTime(0.5)
    SetMes(8)
    WaitTime(0.5)
    OnGameFlag(687)
  else
    OnGameFlag(85)
    SetMes(10)
    WaitTime(0.5)
  end
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(618)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.MARCO)
  if CheckGameFlag(687) == true then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(3)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
