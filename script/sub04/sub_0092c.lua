Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0092c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1012-1019
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 13
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  DispExtraCharacter(false)
  local1.MAGICIAN = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.MAGICIAN, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local1.MAGICIAN)
  local2, local3, local4 = GetUnitPos(local1.MAGICIAN)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.MAGICIAN, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MAGICIAN)
  SetCameraPos(local2, local3, local4 - 0.3)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local1.ITEM_TYPE = 4
  local1.INDEX = 128
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(8)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
  else
    OnGameFlag(85)
    SetMes(9)
    WaitTime(0.5)
    OnGameFlag(693)
  end
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(668)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.MAGICIAN)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
