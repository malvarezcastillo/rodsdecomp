do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0088p.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1003-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 8
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.CLIANT = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.CLIANT, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("アレン ", "Allen　", "Allen　", local1.CLIANT)
  local2, local3, local4 = GetUnitPos(local1.CLIANT)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.CLIANT, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.CLIANT)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(13)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  AddItem(0, 16, 3)
  PlaySe(32, 127)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.CLIANT)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  SetUnitPos(0, -0.66113, 0.007812, 0.22998)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
