do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function ReadUnitPos(unit) -- lines 1003-1005
    local1.x, local1.y, local1.z = GetUnitPos(unit)
  end

  local function JumpUnits(unit1, unit2, height) -- lines 1009-1039
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit1)
    local1.jx2, local1.jy2, local1.jz2 = GetUnitOffset(unit2)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit1, local1.jx, local1.jy + local1.py, local1.jz)
      SetUnitOffset(unit2, local1.jx2, local1.jy2 + local1.py, local1.jz2)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function JumpUnit(unit, height) -- lines 1045-1067
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1071-1075
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1079-1091
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  LoadMesData("s0051e.msg")
  local1.MASTER = SearchUnitID(21, 97)
  local1.LICIRU = SearchUnitID(4, 19)
  local1.NATSU = LoadUnit(21, 98)
  SetUnitPos(local1.NATSU, -0.1706, 0.007812, 0.02392)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local1.MASTER)
  RegistTalkInfoL("ナツメ ", "Natsume　", "Natsume　", local1.NATSU)
  SetUnitDir(local1.NATSU, 1)
  SetBranch(0)
  SetMes(162)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    EndEmotion(local1.LICIRU)
    SetMes(163)
    WaitTime(0.5)
    StartAutoEmotion(local1.LICIRU, 0, 1, 96, true)
    MoveCameraToUnit(local1.MASTER, 30)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(164)
    WaitTime(0.5)
    WaitTime(0.5)
    MoveCameraBetween(local1.LICIRU, 0, 80)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(165)
    WaitTime(0.5)
    SetUnitDir(0, 0)
    WaitTime(0.5)
    SetMes(166)
    WaitTime(0.5)
    SetUnitDir(local1.LICIRU, 3)
    WaitTime(0.5)
    StartEmotion(local1.LICIRU, 7)
    SetMes(167)
    WaitTime(0.5)
    StartEmotion(0, 5)
    WaitTime(0.5)
    SetMes(168)
    WaitTime(0.5)
    EndEmotion(0)
    EndEmotion(local1.LICIRU)
    MoveCameraBetween(0, local1.MASTER, 45)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(169)
    WaitTime(0.5)
    SetUnitDir(0, 3)
    SetMes(170)
    WaitTime(0.5)
    SetMes(171)
    WaitTime(0.5)
    MoveCameraToUnit(0, 20)
    WaitMoveCamera()
    WaitTime(0.1)
    StartEmotion(0, 15, 96, false)
    SetMes(172)
    WaitTime(0.5)
    EndEmotion(0)
    MoveCameraToUnit(local1.MASTER, 45)
    WaitMoveCamera()
    WaitTime(0.1)
    SetMes(173)
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 2)
    MoveCameraBetween(0, local1.NATSU, 60)
    WaitMoveCamera()
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(0, 5)
    StartEmotion(local1.LICIRU, 5)
    StartEmotion(local1.NATSU, 5)
    PlaySe(55)
    WaitTime(0.5)
    SetMes(174)
    WaitTime(0.5)
    SetMes(175)
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 1)
    SetMes(176)
    WaitTime(0.5)
    EndEmotion(0)
    EndEmotion(local1.LICIRU)
    EndEmotion(local1.NATSU)
    MoveCameraToUnit(0, 45)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(177)
    WaitTime(0.5)
    SetMes(178)
    WaitTime(0.5)
    MoveCameraToUnit(local1.MASTER, 30)
    WaitMoveCamera()
    WaitTime(0.1)
    SetMes(179)
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 2)
    MoveCameraBetween(0, local1.NATSU, 60)
    WaitMoveCamera()
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(0, 5)
    StartEmotion(local1.LICIRU, 5)
    StartEmotion(local1.NATSU, 5)
    PlaySe(55)
    WaitTime(0.5)
    SetMes(180)
    WaitTime(0.5)
    SetMes(181)
    WaitTime(0.5)
    SetMes(182)
    WaitTime(0.5)
    SetMes(183)
    WaitTime(0.5)
    SetMes(184)
    WaitTime(0.5)
    SetMes(185)
    WaitTime(0.5)
    SetMes(186)
    WaitTime(0.5)
    WaitTime(0.5)
    SetMes(187)
    WaitTime(0.5)
    WaitTime(0.5)
    EndEmotion(0)
    EndEmotion(local1.LICIRU)
    EndEmotion(local1.NATSU)
    WaitTime(0.5)
    SetUnitDir(0, 0)
    WaitTime(0.5)
    SetMes(188)
    WaitTime(0.5)
    SetMes(189)
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 1)
    WaitTime(0.5)
    SetMes(190)
    WaitTime(0.5)
    MoveCameraToUnit(local1.NATSU, 45)
    WaitMoveCamera()
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 2)
    WaitTime(0.5)
    SetMes(191)
    WaitTime(0.5)
    CharCameraMode(local1.NATSU)
    SetEventMoveSpeedRate(local1.NATSU, 0.7)
    MoveUnit(local1.NATSU, 0.17, 0.0078, 0.67)
    WaitMoveUnit(local1.NATSU)
    SetUnitDir(local1.LICIRU, 0)
    WaitTime(0.5)
    SetUnitDir(local1.NATSU, 2)
    WaitTime(0.5)
    SetMes(192)
    WaitTime(0.5)
    EventCameraMode()
    local1.x, local1.y, local1.z = GetUnitPos(local1.NATSU)
    SetCameraPos(local1.x, local1.y, local1.z + -0.25)
    MoveCameraBetween(local1.LICIRU, 0, 30)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(193)
    WaitTime(0.5)
    MoveUnit(local1.NATSU, 0.85, 0.0078, 0.77)
    WaitMoveUnit(local1.NATSU)
    SetUnitAlpha(local1.NATSU, 0, 0.5)
    SetUnitDir(local1.LICIRU, 2)
    WaitTime(0.5)
    SetMes(194)
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(local1.LICIRU, 24)
    PlaySe(55)
    WaitTime(0.5)
    WaitTime(0.5)
    SetQuestID(51)
    SetQuestTown(5)
    OnGameFlag(981)
  else
    EndEmotion(local1.LICIRU)
    SetMes(195)
    WaitTime(0.5)
    SetUnitDir(local1.LICIRU, 3)
    MoveCameraBetween(0, local1.MASTER, 45)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(196)
    WaitTime(0.5)
    SetMes(197)
    WaitTime(0.5)
    SetMes(198)
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(local1.LICIRU, 2)
    WaitTime(0.5)
    WaitTime(0.5)
  end
  EndEmotion(local1.LICIRU)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  OnGameFlag(980)
  ClearTalkInfo()
  DispExtraCharacter(true)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.MASTER)
  UnloadUnit(local1.NATSU)
  UnloadMesData()
  PlayBgm(9)
  Fadein(true, true, 60)
  WaitFade()
end
