do
  local local1 = {}
  local1.KEY_SHARMAN = SearchUnitID(20, 13)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local1.KEY_SHARMAN)
  LoadMesData("s0090j.msg")
  if CheckGameFlag(1842) == false then
    Fadeout(true, true, 0, 60)
    WaitFade()

    local function GetMidpoint(unit1, unit2) -- lines 1015-1029
      local1.a, local1.b, local1.c = GetUnitPos(unit1)
      local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
      local1.ra = (local1.a + local1.aa) / 2
      local1.rb = (local1.b + local1.bb) / 2
      local1.rc = (local1.c + local1.cc) / 2
      return local1.ra, local1.rb, local1.rc
    end

    DispExtraCharacter(false)
    x, y, z = GetUnitPos(local1.KEY_SHARMAN)
    SetUnitPos(0, x + 0.3, y, z + 0.3)
    SetUnitDisp(local1.KEY_SHARMAN, true)
    SetUnitDir(0, 3)
    local1.DEMOCAMERA_Z = 0.3
    local1.camera = GetCameraDist()
    ChangeCameraDist(110, 1)
    EventCameraMode()
    x, y, z = GetMidpoint(0, local1.KEY_SHARMAN)
    SetCameraPos(x, y, z - local1.DEMOCAMERA_Z)
    WaitTime(0.5)
    Fadein(true, false, 60)
    WaitFade()
    SetMes(7)
    WaitTime(0.5)
    StartAutoEmotion(0, 1, 1)
    PlaySe(54)
    WaitTime(1)
    SetMes(8)
    WaitTime(0.5)
    SetMes(9)
    WaitTime(0.5)
    WaitTime(0.5)
    StartAutoEmotion(0, 5, 0.8)
    PlaySe(55)
    WaitTime(0.9)
    SetMes(10)
    WaitTime(0.5)
    OnGameFlag(1842)
    Fadeout(true, false, 0, 60)
    WaitFade()
    ClearTalkInfo()
    DispExtraCharacter(true)
    ChangeCameraDist(local1.camera)
    WaitCameraDist()
    CharCameraMode(0)
    Fadein(true, true, 60)
    WaitFade()
  else
    SetMes(7)
    WaitTime(0.5)
  end
  UnloadMesData()
end
