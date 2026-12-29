Fadeout(true, true, 0, 60)
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 1005-1027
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

  local function MoveCameraToUnit(unit, duration) -- lines 1033-1037
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1041-1053
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1057-1063
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1067-1221
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  LoadMesData("mes_famequest03.msg")
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 18, 0)
  HideParty(0, false)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  local1.x, local1.y, local1.z = -0.7999999999999999, 0.0078, 0.19999999999999996
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.HEROINE, local1.x + 0.35, local1.y, local1.z + 0.15)
  SetUnitPos(local1.LICIRU, local1.x + 0.15, local1.y, local1.z + 0.35)
  SetCameraPos(-0.04, 0.0078, -1.5)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0.3)
  MoveCameraBetween3(0, local1.HEROINE, local1.LICIRU, 1)
  WaitTime(0.5)
  Fadein(true, false, 30)
  WaitFade()
  JumpUnit(local1.LICIRU, 0.5)
  WaitTime(0.5)
  SetMes(0)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  WaitTime(1.2)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  StartEmotion(0, 5)
  WaitTime(0.5)
  SetMes(3)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(7)
  StartEmotion(local1.LICIRU, 2)
  WaitTime(0.5)
  SetMes(8)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.2)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(60)
  WaitFrame(60)
  WaitFade()
  WaitMoveUnit(0)
  SetUnitPos(0, 0.45, 0.0078, 1.38)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(1, false)
  HideParty(2, false)
  DispExtraCharacter(true)
  OnGameFlag(334)
  OnGameFlag(339)
  SetMainQuestID(52)
  ChangeMap(5, 0, 0)
  Fadein(true, true, 30)
  WaitFade()
end
