Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0021p.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1017-1031
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 13
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.2
  DispExtraCharacter(false)
  local1.JUDGE = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.JUDGE, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジャッジ ", "Judge　", "Judge　", local1.JUDGE)
  local2, local3, local4 = GetUnitPos(local1.JUDGE)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.JUDGE, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.JUDGE)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(1)
  WaitTime(0.5)
  local1.ITEM_TYPE = 11
  local1.INDEX = 38
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(5)
    WaitTime(0.5)
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
    OnGameFlag(684)
  else
    OnGameFlag(85)
    SetMes(0)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.JUDGE)
  if CheckGameFlag(684) == true then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
