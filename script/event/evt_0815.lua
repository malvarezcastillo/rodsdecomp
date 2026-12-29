Fadeout(false, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function local2(arg1, arg2) -- lines 997-999
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + 0.1 + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1002-1079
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
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1081-1084
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1086-1117
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(180)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0, 0.0078, -3)
  SetUnitPos(local1.VISERUK, 0, 0.0078, -3)
  SetUnitPos(local1.LICIRU, 0, 0.0078, -3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetCameraToUnit(0)
  SetCameraPos(0, 0.0078, 1.4)
  OnGameFlag(4000)
  LoadMesData("d0815.msg")
  WaitTime(1)
  PlayBgm(12)
  SetFieldBgmNo(12)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  MoveCamera(80, 0, 0.0078, 0)
  ChangeCameraDist(120, 80)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitPos(local1.VISERUK, 0, 0.0078, -0.9)
  MoveUnit(local1.VISERUK, 0, 0, 1.3, true)
  WaitMoveUnit(local1.VISERUK)
  SetUnitPos(0, 0.5, 0.0078, -1.5)
  SetUnitPos(local1.LICIRU, -0.5, 0.0078, -1.5)
  MoveUnit(0, -0.1, 0, 1.5, true)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, 0.2, 0, 1.35, true)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(0, 0)
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  StartEmotion(0, 1)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(1)
  SetUnitDir(local1.VISERUK, 2)
  WaitTime(0.5)
  SetMes(2)
  local2(local1.LICIRU, 30)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 1)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.2)
  StartAutoEmotion(local1.LICIRU, 5, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  SetUnitDir(local1.VISERUK, 3)
  WaitTime(0.5)
  SetMes(4)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  OffGameFlag(4000)
  PlacePartyNearHero()
  OnGameFlag(69)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
end
