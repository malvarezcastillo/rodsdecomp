Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0109b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1000-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 81
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  DispExtraCharacter(false)
  local1.OSUKAL = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.OSUKAL, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オスカル ", "Oscar　", "Oscar　", local1.OSUKAL)
  local2, local3, local4 = GetUnitPos(local1.OSUKAL)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.OSUKAL, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.OSUKAL)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.OSUKAL, 22)
  WaitTime(1)
  EndEmotion(local1.OSUKAL)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.OSUKAL)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
