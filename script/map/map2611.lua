local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.95
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = -0.1,
  X1 = 12,
  Y1 = 2,
  Z1 = -0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.9,
  Y0 = -2,
  Z0 = -0.5,
  X1 = 5.7,
  Y1 = 2,
  Z1 = 5.5,
  Action = 0,
  MapType = 26,
  MapNo = 10,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 6.1,
  X1 = 12,
  Y1 = 2,
  Z1 = 6.3,
  Action = 0,
  MapType = 26,
  MapNo = 15,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(129) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2611.lbn",
    X = 10.9382,
    Y = 0.0078,
    Z = 5.14184
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.2358,
  Y = 0.0078,
  Z = 0.7393
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.7397,
  Y = 0.0078,
  Z = 0.7393
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.9949,
  Y = 0.0078,
  Z = 3.2891
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(8)
