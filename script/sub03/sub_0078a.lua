ChangeMapDefaultPos(3, 6, 0)
if CheckGameFlag(1593) == true and CheckGameFlag(1594) == true then
  ChangeScript("/script/sub03/sub_0078c.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0078e.lbn")
  return
end
