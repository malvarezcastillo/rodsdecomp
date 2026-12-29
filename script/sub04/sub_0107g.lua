Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 998-1060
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

  local local3, local4, local5
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("s0107g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1077-1084
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1086-1105
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  DispExtraCharacter(false)
  local1.LAKE_PHANTOM = LoadUnit(21, 21, 41, 11)
  SetUnitPos(local1.LAKE_PHANTOM, -9.349609, 0.007812, -8.818115)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfo("謎の女", local1.LAKE_PHANTOM)
  local3, local4, local5 = GetUnitPos(local1.LAKE_PHANTOM)
  SetUnitPos(0, local3 + 0.3, local4, local5 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.LAKE_PHANTOM, 2)
  SetUnitMotion(local1.LAKE_PHANTOM, 9)
  SetUnitFixMotionFlag(local1.LAKE_PHANTOM, false)
  SetUnitAlpha(local1.LAKE_PHANTOM, 0.8, 0)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_LAKE_PHANTOM = 90
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.LAKE_PHANTOM)
  SetCameraPos(local3, local4, local5 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.LAKE_PHANTOM, 1)
  StartAutoEmotion(local1.LAKE_PHANTOM, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.LAKE_PHANTOM, 10, 1.5)
  WaitTime(2)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(1)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(19)
  WaitTime(0.5)
  if GetBranchResult() == 1 then
    SetBranch(0)
    SetMes(20)
    WaitTime(0.5)
    if GetBranchResult() == 1 then
      SetBranch(0)
      SetMes(21)
      WaitTime(0.5)
      if GetBranchResult() == 1 then
        SetBranch(0)
        SetMes(22)
        WaitTime(0.5)
        if GetBranchResult() == 0 then
          SetBranch(0)
          SetMes(23)
          WaitTime(0.5)
          if GetBranchResult() == 1 then
            SetBranch(0)
            SetMes(24)
            WaitTime(0.5)
            if GetBranchResult() == 1 then
              SetBranch(0)
              SetMes(25)
              WaitTime(0.5)
              if GetBranchResult() == 0 then
                SetBranch(0)
                SetMes(26)
                WaitTime(0.5)
                if GetBranchResult() == 0 then
                  SetBranch(0)
                  SetMes(27)
                  WaitTime(0.5)
                  if GetBranchResult() == 0 then
                    SetBranch(0)
                    SetMes(28)
                    WaitTime(0.5)
                    if GetBranchResult() == 0 then
                      SetBranch(0)
                      SetMes(29)
                      WaitTime(0.5)
                      if GetBranchResult() == 1 then
                        SetBranch(0)
                        SetMes(30)
                        WaitTime(0.5)
                        if GetBranchResult() == 0 then
                          SetBranch(0)
                          SetMes(31)
                          WaitTime(0.5)
                          if GetBranchResult() == 1 then
                            SetBranch(0)
                            SetMes(32)
                            WaitTime(0.5)
                            if GetBranchResult() == 1 then
                              SetBranch(0)
                              SetMes(33)
                              WaitTime(0.5)
                              if GetBranchResult() == 1 then
                                OnGameFlag(649)
                              end
                            end
                          end
                        end
                      end
                    end
                  end
                end
              end
            end
          end
        end
      end
    end
  end
  if CheckGameFlag(649) == true then
    SetMes(34)
    WaitTime(0.5)
    SetMes(35)
    WaitTime(0.5)
    SetMes(36)
    WaitTime(0.5)
    PlaySe(4, 127)
    SetMes(43)
    WaitTime(0.5)
    AddItem(22, 23, 1)
    SetMes(37)
    WaitTime(0.5)
    SetMes(38)
    WaitTime(0.5)
    StartAutoEmotion(0, 0, 1)
    PlaySe(41)
    WaitTime(0.5)
    SetMes(39)
    WaitTime(0.5)
  else
    SetMes(40)
    WaitTime(0.5)
    StartAutoEmotion(0, 19, 1)
    PlaySe(52)
    WaitTime(1.5)
    SetMes(41)
    WaitTime(0.5)
    SetMes(42)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(648)
  UnloadUnit(local1.LAKE_PHANTOM)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(5)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeMap(13, 4, 0)
  SetUnitPos(0, -7.3, 0.0078, -3.18)
  PlacePartyNearHero()
  DeleteAllEnemy()
  Fadein(true, true, 60)
  WaitTime(0.5)
  WaitFade()
end
